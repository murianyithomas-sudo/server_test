#include <mysql/jdbc.h>
#include "db_config.h"
#include "models/student.h"
#include <vector>

sql::Connection *getConnection()
{
    sql::mysql::MySQL_Driver *driver = sql::mysql::get_mysql_driver_instance();
    return driver->connect(DB_HOST, DB_USER, DB_PASSWORD);
}

void createStudent(std::string name, int age, std::string course)
{
    sql::Connection *con = getConnection();
    con->setSchema(DB_NAME);
    sql::PreparedStatement *pstmt = con->prepareStatement("INSERT INTO students (name, age, course) VALUES (?, ?, ?)");
    pstmt->setString(1, name);
    pstmt->setInt(2, age);
    pstmt->setString(3, course);
    pstmt->executeUpdate();
    delete pstmt;
    delete con;
}