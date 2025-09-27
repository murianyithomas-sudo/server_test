#include 'db_config.h'
#include <mysql/jdbc.h>
#include <iostream>

sql::Connection* createConnection() {
    sql::Driver* driver;
    sql::Connection* con;

    try {
        driver = get_driver_instance();
        con = driver->connect(DB_HOST, DB_USER, DB_PASSWORD);
        con->setSchema(DB_NAME);
    } catch (sql::SQLException &e) {
        std::cerr << "Error connecting to database: " << e.what() << std::endl;
        return nullptr;
    }

    return con;
}