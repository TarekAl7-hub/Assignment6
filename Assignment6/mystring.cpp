//
// Created by alhita01 on 09.12.2025.
//

#include "mystring.h"
#include <cstring>
#include <filesystem>

//Default Constructer
stringexercise::mystring::mystring() {
    occupied = 0;
    capacity = 10;
    sequence = nullptr;

}
//Constructer with a pointer argument
stringexercise::mystring::mystring(const char str[]) {
    occupied = strlen(str);
    const char end = '\0';
    capacity = occupied;
    sequence = new char[capacity + end ];
    strcpy(sequence, str);


}
//Conctructor with a standard String from the C++ stdlib
stringexercise::mystring::mystring(const std::string str) {
    occupied = str.length();
    const char end = '\0';
    capacity = occupied + 1;
    sequence = new char[capacity];
    sequence[occupied] = end;
    strcpy(sequence, str.c_str());
}
//The copy Constructor
stringexercise::mystring::mystring(const mystring &source) {
    occupied = source.occupied;
    capacity = source.capacity;
    const char end = '\0';
    //You must NOT copy the pointer directly
    //otherwise both objects use the same memory and
    //deleting one will break the other.
    sequence = new char[capacity + 1];
    // this line "new char[5];" means allocate on the heap a new array
    //big enoph for 5 char and return a pointer to the first element
    //of that array
    sequence[occupied] = end;
    strcpy(sequence, source.sequence);
}

stringexercise::mystring::~mystring() {
    delete[] sequence;
    //it deletes the array pointed by sequence but it dose
    //not delte the sequence pointer
    sequence = nullptr;
    //to avoid dangling pointer
}

stringexercise::mystring & stringexercise::mystring::operator+=(const mystring &addend) {
    this -> occupied = occupied + addend.occupied;
    this -> capacity = capacity + addend.capacity;
    delete [] sequence;
    //preventing memory leaks
    sequence = new char[capacity + 1];
    strcpy(sequence, addend.sequence);
    sequence[occupied] = '\0';
    return *this;
}

stringexercise::mystring & stringexercise::mystring::operator+=(const char addend[]) {
    this -> occupied = occupied + strlen(addend);
    this -> capacity = capacity + strlen(addend);
    delete [] sequence;
    sequence = new char[capacity + 1];
    strcpy(sequence, addend);
    sequence[occupied] = '\0';
    return *this;
}

stringexercise::mystring & stringexercise::mystring::operator+=(const char addend) {
    char* old_sequence = sequence;              // save old pointer
    size_t old_occupied = occupied;            // save old size

    occupied = old_occupied + 1;
    capacity = old_occupied + 1;               // or increase more if you want growth strategy

    sequence = new char[capacity + 1];         // +1 for null terminator

    if (old_sequence) {                        // copy old content if exists
        std::strcpy(sequence, old_sequence);
    } else {
        sequence[0] = '\0';
    }

    sequence[old_occupied] = addend;           // append new char
    sequence[occupied] = '\0';                 // null terminator

    delete[] old_sequence;                      // delete old memory
    return *this;
}




