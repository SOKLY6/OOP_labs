#include <iostream>
#include <limits>
#include <strstream>

#include "interface.h"
#include "str_ops.h"


int main(){
    begin_programm();
    int command_number{};
    char* buf_str = new char[BUFSIZ];
    int res{};
    if (buf_str == nullptr){
        std::cout << "Error of allocation memory" << std::endl;
        return ALLOCATION_MEMORY_ERROR;
    }
    // char buf[BUFSIZ];
    while (true){
        res = 0;
        menu();
        // std::cin.getline(buf, BUFSIZ, '\n');
        // {
        //     std::strstream str;
        //     str << buf;
        //     str >> command_number;
        // }
        if (!(std::cin >> command_number)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid command number" << std::endl;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (command_number){
            case 1:
                res = input_str(buf_str);
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 2:
                res = output_str(buf_str);
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 3:
                res = output_len_str(buf_str);
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 4:
                res = input_and_output_str(buf_str);
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 5:
                res = input_and_output_substr(buf_str);
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 6:
                res = compare_two_strings();
                if (res){
                    continue;
                }
                std::cout << "Success" << std::endl;
                continue;
            case 0:
                break;
            default:
                std::cout << "Invalid command number" << std::endl;
                res = VALUE_ERROR;
        }
        if (res){
            switch (res)
            {
            case ALLOCATION_MEMORY_ERROR:
                std::cout << "Error of allocation memory" << std::endl;
                continue;
            case VALUE_ERROR:
                std::cout << "Value error" << std::endl;
                continue;
            case NULLPRT_ERROR:
                std::cout << "Nullptr error" << std::endl;
                continue;
        }
    }
    str_delete(buf_str);
    return 0;
    }
}