include("C:/Users/Michis PC/Desktop/table_calc/build/Desktop_Qt_6_11_0_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/table_calc-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase;qtdeclarative")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "C:/Users/Michis PC/Desktop/table_calc/build/Desktop_Qt_6_11_0_MinGW_64_bit-Debug/table_calc.exe"
    GENERATE_QT_CONF
)
