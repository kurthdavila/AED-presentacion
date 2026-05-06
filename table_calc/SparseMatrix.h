#ifndef SPARSEMATRIX_H
#define SPARSEMATRIX_H
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

template <class T>
class Node {
public:
    T data;
    int pos_row;
    int pos_col;
    Node<T> *next_row = nullptr, *prev_row = nullptr;
    Node<T> *next_col = nullptr, *prev_col = nullptr;

    Node(T data, int pos_row, int pos_col)
        : data(data), pos_row(pos_row), pos_col(pos_col) {}
};

template <class T>
class SparseMatrix {
private:
    vector<Node<T>*> rows;
    vector<Node<T>*> cols;
    int n_rows;
    int n_cols;

    // Helper: Validar si los índices están dentro de la matriz
    bool isValid(int r, int c) const {
        return (r >= 0 && r < n_rows && c >= 0 && c < n_cols);
    }

    // Helper: Encontrar el primer nodo en un rango y no repetir código
    Node<T>* getFirstNodeInRange(int startRow, int endRow, int startCol, int endCol) {
        for (int i = startRow; i <= endRow; i++) {
            Node<T>* temp = rows[i];
            while (temp && temp->pos_col < startCol) temp = temp->next_col;
            if (temp && temp->pos_col <= endCol) return temp;
        }
        return nullptr;
    }

public:
    SparseMatrix(int n_rows, int n_cols) : n_rows(n_rows), n_cols(n_cols) {
        rows.resize(n_rows, nullptr);
        cols.resize(n_cols, nullptr);
    }

    ~SparseMatrix() {
        for (int i = 0; i < n_rows; ++i) {
            Node<T>* current = rows[i];
            while (current) {
                Node<T>* next = current->next_col;
                delete current;
                current = next;
            }
        }
    }

    void print() {
        for (int i = 0; i < n_rows; ++i) {
            Node<T>* temp = rows[i];
            cout << "Fila " << i << ": ";
            while (temp) {
                cout << "[" << temp->pos_col << ":" << temp->data << "] -> ";
                temp = temp->next_col;
            }
            cout << "NULL" << endl;
        }
    }

    // --- 1. BÚSQUEDA ---
    Node<T>* findNode(int r, int c) {
        if (!isValid(r, c)) return nullptr;

        Node<T>* temp = rows[r];
        while (temp != nullptr && temp->pos_col < c) {
            temp = temp->next_col;
        }

        if (temp != nullptr && temp->pos_col == c) return temp;
        return nullptr;
    }

    // --- 2. INSERCIÓN / ACTUALIZACIÓN ---
    void insertOrReplaceNode(T val, int r, int c) {
        if (!isValid(r, c)) {
            cerr << "Error de insercion: Indice (" << r << "," << c << ") fuera de rango.\n";
            return;
        }

        Node<T>* existing = findNode(r, c);
        if (existing) {
            existing->data = val;
            return;
        }

        Node<T>* newNode = new Node<T>(val, r, c);

        // Inserción en Fila (Horizontal)
        if (rows[r] == nullptr || rows[r]->pos_col > c) {
            newNode->next_col = rows[r];
            if (rows[r]) rows[r]->prev_col = newNode;
            rows[r] = newNode;
        } else {
            Node<T>* temp = rows[r];
            while (temp->next_col != nullptr && temp->next_col->pos_col < c) {
                temp = temp->next_col;
            }
            newNode->next_col = temp->next_col;
            newNode->prev_col = temp;
            if (temp->next_col) temp->next_col->prev_col = newNode;
            temp->next_col = newNode;
        }

        // Inserción en Columna (Vertical)
        if (cols[c] == nullptr || cols[c]->pos_row > r) {
            newNode->next_row = cols[c];
            if (cols[c]) cols[c]->prev_row = newNode;
            cols[c] = newNode;
        } else {
            Node<T>* temp = cols[c];
            while (temp->next_row != nullptr && temp->next_row->pos_row < r) {
                temp = temp->next_row;
            }
            newNode->next_row = temp->next_row;
            newNode->prev_row = temp;
            if (temp->next_row) temp->next_row->prev_row = newNode;
            temp->next_row = newNode;
        }
    }

    // --- 3. ELIMINACIÓN INDIVIDUAL ---
    void deleteNode(int r, int c) {
        if (!isValid(r, c)) {
            cerr << "Error de borrado: Indice (" << r << "," << c << ") fuera de rango.\n";
            return;
        }

        Node<T>* target = findNode(r, c);
        if (!target) {
            cerr << "Aviso: No existe nodo en (" << r << "," << c << ") para borrar.\n";
            return;
        }

        // Desconectar Horizontal
        if (target->prev_col) target->prev_col->next_col = target->next_col;
        else rows[r] = target->next_col;
        if (target->next_col) target->next_col->prev_col = target->prev_col;

        // Desconectar Vertical
        if (target->prev_row) target->prev_row->next_row = target->next_row;
        else cols[c] = target->next_row;
        if (target->next_row) target->next_row->prev_row = target->prev_row;

        delete target;
    }

    // --- 4. ELIMINACIÓN MASIVA ---
    void deleteRow(int r) {
        if (r < 0 || r >= n_rows) {
            cerr << "Error: Fila " << r << " inexistente.\n";
            return;
        }
        while (rows[r] != nullptr) {
            deleteNode(r, rows[r]->pos_col);
        }
        cout << "Fila " << r << " limpiada.\n";
    }

    void deleteCol(int c) {
        if (c < 0 || c >= n_cols) {
            cerr << "Error: Columna " << c << " inexistente.\n";
            return;
        }
        while (cols[c] != nullptr) {
            deleteNode(cols[c]->pos_row, c);
        }
        cout << "Columna " << c << " limpiada.\n";
    }

    void deleteRange(int r1, int c1, int r2, int c2) {
        int startRow = max(0, min(r1, r2)), endRow = min(n_rows - 1, max(r1, r2));
        int startCol = max(0, min(c1, c2)), endCol = min(n_cols - 1, max(c1, c2));

        for (int i = startRow; i <= endRow; ++i) {
            Node<T>* current = rows[i];
            while (current != nullptr) {
                Node<T>* next = current->next_col; // Guardar antes de borrar
                if (current->pos_col >= startCol && current->pos_col <= endCol) {
                    deleteNode(current->pos_row, current->pos_col);
                }
                if (current->pos_col > endCol) break;
                current = next;
            }
        }
    }

    // --- 5. OPERACIONES MATEMÁTICAS ---
    T sumRow(int r) {
        if (r < 0 || r >= n_rows) {
            cerr << "Error Suma: Fila " << r << " fuera de rango.\n";
            return 0;
        }
        T total = 0;
        Node<T>* temp = rows[r];
        while (temp) {
            total += temp->data;
            temp = temp->next_col;
        }
        return total;
    }

    T sumCol(int c) {
        if (c < 0 || c >= n_cols) {
            cerr << "Error Suma: Columna " << c << " fuera de rango.\n";
            return 0;
        }
        T total = 0;
        Node<T>* temp = cols[c];
        while (temp) {
            total += temp->data;
            temp = temp->next_row;
        }
        return total;
    }

    double averageRange(int r1, int c1, int r2, int c2) {
        int startRow = max(0, min(r1, r2)), endRow = min(n_rows - 1, max(r1, r2));
        int startCol = max(0, min(c1, c2)), endCol = min(n_cols - 1, max(c1, c2));

        T total = 0;
        int count = 0;

        for (int i = startRow; i <= endRow; i++) {
            Node<T>* curr = rows[i];
            while (curr && curr->pos_col <= endCol) {
                if (curr->pos_col >= startCol) {
                    total += curr->data;
                    count++;
                }
                curr = curr->next_col;
            }
        }
        if (count == 0) {
            cout << "Aviso: Rango vacio, promedio es 0.\n";
            return 0;
        }
        return (double)total / count;
    }

    // --- OBTENER MÍNIMO ---
    T getMinRange(int r1, int c1, int r2, int c2) {
        int startRow = max(0, min(r1, r2)), endRow = min(n_rows - 1, max(r1, r2));
        int startCol = max(0, min(c1, c2)), endCol = min(n_cols - 1, max(c1, c2));

        Node<T>* first = getFirstNodeInRange(startRow, endRow, startCol, endCol);
        if (!first) {
            cerr << "Error: Rango vacio para Min.\n";
            return T(); // Retorna el valor por defecto (ej. 0)
        }

        T minV = first->data;
        for (int i = startRow; i <= endRow; i++) {
            Node<T>* curr = rows[i];
            while (curr && curr->pos_col <= endCol) {
                if (curr->pos_col >= startCol) {
                    if (curr->data < minV) minV = curr->data;
                }
                curr = curr->next_col;
            }
        }
        return minV;
    }

    // --- OBTENER MÁXIMO ---
    T getMaxRange(int r1, int c1, int r2, int c2) {
        int startRow = max(0, min(r1, r2)), endRow = min(n_rows - 1, max(r1, r2));
        int startCol = max(0, min(c1, c2)), endCol = min(n_cols - 1, max(c1, c2));

        Node<T>* first = getFirstNodeInRange(startRow, endRow, startCol, endCol);
        if (!first) {
            cerr << "Error: Rango vacio para Max.\n";
            return T();
        }

        T maxV = first->data;
        for (int i = startRow; i <= endRow; i++) {
            Node<T>* curr = rows[i];
            while (curr && curr->pos_col <= endCol) {
                if (curr->pos_col >= startCol) {
                    if (curr->data > maxV) maxV = curr->data;
                }
                curr = curr->next_col;
            }
        }
        return maxV;
    }



};



// //TEST:
// int main() {
//     // Crear una matriz de 5x5
//     SparseMatrix<double> m(5, 5);

//     cout << "--- TEST 1: INSERCION ---" << endl;
//     m.insertOrReplaceNode(10.5, 0, 0);
//     m.insertOrReplaceNode(20.0, 0, 2);
//     m.insertOrReplaceNode(30.0, 2, 2);
//     m.insertOrReplaceNode(40.0, 4, 4);
//     m.insertOrReplaceNode(5.0, 0, 0); // Reemplazo de 10.5 por 5.0
//     m.print();

//     cout << "\n--- TEST 2: OPERACIONES MATEMATICAS ---" << endl;
//     cout << "Suma Fila 0: " << m.sumRow(0) << " (Esperado: 25.0)" << endl;
//     cout << "Suma Col 2: " << m.sumCol(2) << " (Esperado: 50.0)" << endl;
//     cout << "Promedio Rango (0,0 a 2,2): " << m.averageRange(0, 0, 2, 2) << " (Esperado: 18.33)" << endl;

//     cout << "\n--- TEST 3: MIN / MAX ---" << endl;
//     cout << "Min en Rango (0,0 a 4,4): " << m.getMinRange(0, 0, 4, 4) << " (Esperado: 5.0)" << endl;
//     cout << "Max en Rango (0,0 a 4,4): " << m.getMaxRange(0, 0, 4, 4) << " (Esperado: 40.0)" << endl;

//     cout << "\n--- TEST 4: ELIMINACION ---" << endl;
//     cout << "Borrando nodo (0,2)..." << endl;
//     m.deleteNode(0, 2);
//     m.print();

//     cout << "\nBorrando fila 0 por completo..." << endl;
//     m.deleteRow(0);
//     m.print();

//     cout << "\n--- TEST 5: ERRORES DE RANGO ---" << endl;
//     m.insertOrReplaceNode(100, 10, 10); // Fuera de rango
//     m.deleteNode(-1, 0);              // Fuera de rango

//     return 0;
// }
#endif // SPARSEMATRIX_H
