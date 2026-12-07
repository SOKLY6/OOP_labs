#include <iostream>

#include "interface.h"


void begin_programm() {
    std::cout << "        ____                   ____\n";
    std::cout << "      /  \\  \\_---------------_/  /  \\\n";
    std::cout << "     (    \\\\                   //    )\n";
    std::cout << "      \\____/                   \\____/\n";
    std::cout << "      //                           \\\\\n";
    std::cout << "     /         ( @ _   _ @ )         \\\n";
    std::cout << "    /(              \\ /              )\\\n";
    std::cout << "   /((          ( >_/\\_< )           ))\\\n";
    std::cout << "  //                                   \\\\\n";
    std::cout << " /        _----_           _----_        \\\n";
    std::cout << "/       /         /|||\\          \\       \\\n";
    std::cout << "(       (_       =/|||||\\=      _)       )\n";
    std::cout << "(         -----/  \\___/  \\-----          |\n";
    std::cout << " \\             (           )            /\n";
    std::cout << "  (\\            \\         /            /)\n";
    std::cout << "    \\_           )       (           //\n";
    std::cout << "      _ - (___ ) -_______- ( ___ ) - _\n";
}


void menu(){
    std::cout << "\n1. Ввести строку" << std::endl;
    std::cout << "2. Напечатать" << std::endl;
    std::cout << "3. Длина" << std::endl;
    std::cout << "4. Скопировать в буфер и напечатать" << std::endl;
    std::cout << "5. Скопировать подстроку в буфер и напечатать" << std::endl;
    std::cout << "6. Сравнить 2 строки" << std::endl;
    std::cout << "0. Выход из программы" << std::endl;
    std::cout << "\nВведите цифру действия:" << std::endl;
}


int input_str(char* buf_str){
    std::cout << "Input string:" << std::endl;
    if (!(std::cin.getline(buf_str, BUFSIZ))){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return VALUE_ERROR;
    }
    return 0;
}


int output_str(char* buf_str){
    std::cout << "Output string:" << std::endl;
    std::cout << buf_str << std::endl;
    return 0;
}


int output_len_str(char* buf_str){
    std::cout << "Length of string:" << std::endl;
    std::cout << str_len(buf_str) << std::endl;
    return 0;
}


int input_and_output_str(char*& buf_str){
    char* new_str = new char[BUFSIZ];
    if (new_str == nullptr){
        return ALLOCATION_MEMORY_ERROR;
    }
    int res = input_str(new_str);
    if (res){
        return res;
    }
    str_delete(buf_str);
    buf_str = new_str;
    res = output_str(buf_str);
    if (res){
        return res;
    }
    return 0;
}


int input_and_output_substr(char*& buf_str){
    char* substr;
    int res;
    std::cout << "Last inputing string: " << buf_str << std::endl;
    std::cout << "Введите 2 числа через пробел: с какого символа копировать строку и длина строки" << std::endl;
    std::size_t pos{}, len{};
    if (!(std::cin >> pos >> len)){
        std::cin.clear();
        return VALUE_ERROR;
    }
    if (pos < 1 or (pos - 1 + len) > str_len(buf_str)){
        return VALUE_ERROR;
    }
    pos--;
    substr = str_substr(buf_str, pos, len);
    if (substr == nullptr){
        return ALLOCATION_MEMORY_ERROR;
    }
    str_delete(buf_str);
    buf_str = substr;
    res = output_str(buf_str);
    if (res){
        return res;
    }
    return 0;
}


int compare_two_strings(){
    char* first_str = new char[BUFSIZ];
    char* second_str = new char[BUFSIZ];
    if (first_str == nullptr or second_str == nullptr){
        return ALLOCATION_MEMORY_ERROR;
    }
    std::cout << "Введите первую строку для сравнения:" << std::endl;
    if (!(std::cin.getline(first_str, BUFSIZ))){
        str_delete(first_str);
        str_delete(second_str);
        std::cin.clear();
        return VALUE_ERROR;
    }
    std::cout << "Введите вторую строку для сравнения:" << std::endl;
    if (!(std::cin.getline(second_str, BUFSIZ))){
        str_delete(first_str);
        str_delete(second_str);
        std::cin.clear();
        return VALUE_ERROR;
    }
    int res = str_compare(first_str, second_str);
    if (res > 0){
        std::cout << "Первая строка лексикографически больше второй" << std::endl;
    } else if (res < 0){
        std::cout << "Вторая строка лексикографически больше первой" << std::endl;
    } else {
        std::cout << "Строки равны" << std::endl;
    }
    str_delete(first_str);
    str_delete(second_str);
    return 0;
}