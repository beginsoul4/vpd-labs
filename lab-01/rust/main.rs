fn main() {
    let student_name_ru = "Панаитов Павел Ильич";
    let student_name_en = "Pavel";
    let student_number = 19;
    let group_name = "М3О-104БВ-26";
    let language_name = "Rust";

    let student_id = format!("{}/{:02}", group_name, student_number);
    let control_value = 304 * student_number;
    println!("Hello to 304 from {}, number {}, group {}!", student_name_en, student_number, group_name);//rustc rust/main.rs -o rust/main
    println!("Привет, 304! Это {}, номер {}, группа {}!", student_name_ru, student_number, group_name);
    println!("Student ID: {} | Language: {} | Control: {}", student_id, language_name, control_value);
    println!("Formed student_id: {}", student_id); //// ./rust/main
}
