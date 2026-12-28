// Code shared by all C++ word count versions
#pragma once
// A word is a run of ASCII letters. Every other byte separates words.
inline bool is_letter(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}
