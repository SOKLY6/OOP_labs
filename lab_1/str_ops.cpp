#include <iostream>

#include "str_ops.h"


char* str_alloc(const char* src){
    std::size_t len_src = str_len(src);
    char* res = new char[BUFSIZ];
    for (std::size_t i = 0; src[i] != '\0'; i++){
        res[i] = src[i];
    }
    res[len_src] = '\0';
    return res;
}


std::size_t str_len(const char* s){
    std::size_t len = 0;
    for (; s[len] != '\0'; len++);
    return len;
}


void str_copy(char* dst, const char* src){
    while (*src != '\0'){
        *dst = *src;
        dst++; src++;
    }
    *dst = '\0';
    return;
}


void str_delete(char*& s){
    delete [] s;
    s = nullptr;
    return;
}


void str_print(const char* s){
    std::cout << s << std::endl;
    return;
}


char* str_substr(const char* s, size_t pos, size_t len){
    char* str_res = new char[BUFSIZ];
    char* temp = str_res;
    while (len != 0){
        *temp = s[pos];
        pos++; temp++; len--;
    }
    *temp = '\0';
    return str_res;
}


int str_compare(const char* a, const char* b){
    while(*a != '\0' and *b != '\0' and *a == *b){
        a++;
        b++;
    }
    return (int)(*a) - (int)(*b);
}
