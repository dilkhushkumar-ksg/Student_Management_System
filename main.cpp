#include <iostream>
#include <mysql.h>   // MySQL C API header
using namespace std;

#define HOST "localhost"
#define USER "root"
#define PASS ""
#define DB   "dilkhush_bhavesh"

MYSQL *conn;

void connectDB() {
    conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, HOST, USER, PASS, DB, 0, NULL, 0)) {
        cout << "Connection failed: " << mysql_error(conn) << endl;
    } else {
        cout << "Connected successfully\n";
    }
}

void addStudent() {
    cout << "add student\n";
    string name, course;
    int age;
    cout<<"enter name:";
    cin >> name;
    cout<<"enter age:";
    cin >> age;
    cout<<"enter course name:";
    cin >> course;
    char query[400];
    sprintf(query,"INSERT INTO students(name, age, course) VALUES('%s', %d, '%s')",
        name.c_str(), age, course.c_str());
   if (mysql_query(conn, query)) {
        cout << "insertion failed: " << mysql_error(conn) << endl;
    } else {
        cout << "Student added successfully!\n";
    }

}
void viewStudent(){
    if(mysql_query(conn, "SELECT * FROM students")) {
            cout << "Query Failed!" << endl;
    return;
}
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\nID\tName\tAge\tCourse\n";
    cout << "-----------------------\n";

    while((row = mysql_fetch_row(res))){
        cout << row[0] << "\t"
             << row[1] << "\t"
             << row[2] << "\t"
             << row[3] << endl;
    }

        mysql_free_result(res);

}
void deleteStudent() {
    cout << "delete student\n";
    int id;
    cout<<"enter your id: ";
    cin>>id;
    char query[200];
    sprintf(query, "DELETE FROM students WHERE id=%d", id);
   if(mysql_query(conn, query))
    cout<<"deletion failed"<<mysql_error(conn)<<endl;
    else
        cout<<"deleted successfully\n";

}

int main() {
    connectDB();
    while (true) {
        int choice;
        cout << "--- STUDENT MANAGEMENT SYSTEM ---\n";
        cout << "---------------------------------\n";
        cout << "1. Add Student\n";
        cout << "2. View Student\n";
        cout << "3. Delete Student\n";
        cout << "4. Exit\n";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudent(); break;
            case 3: deleteStudent(); break;
            case 4:
                cout << "\n\nThank you for using my app\n";

                return 0;
            default:
                cout << "\nInvalid choice\n";
        }
    }
    return 0;
}
