#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    const string student_name_ru = "Панаитов Павел Ильич";
    const string student_name_en = "Pavel";
    const int student_number = 19;
    const string group_name = "М3О-104БВ-26";
    const string language_name = "C++";
    ostringstream id;
    id << group_name << '/' << setfill('0') << setw(2) << student_number;
    const string student_id = id.str();
    const int control_value = 304 * student_number;

    cout << "Hello to 304 from " << student_name_en << ", number "
              << student_number << ", group " << group_name << "!\n";
    cout << "Привет, 304! Это " << student_name_ru << ", номер "
              << student_number << ", группа " << group_name << "!\n";
    cout << "Student ID: " << student_id << " | Language: " << language_name
              << " | Control: " << control_value << '\n';
}
