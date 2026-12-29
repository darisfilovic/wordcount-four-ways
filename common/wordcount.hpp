// Code shared by all C++ word count versions
#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <string_view>   // std::string_view

using Counts = std::unordered_map<std::string, std::uint64_t>;

// A word is a run of ASCII letters. Every other byte separates words.
inline bool is_letter(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Adds the words of `text` to `counts`. A string_view shows a part of a string without copying it.
inline void count_words(std::string_view text, Counts &counts)
{
    std::string word; // the word we are building right now

    // Visit every byte of the text. `unsigned char` keeps values between 0..255 (never negative)
    for (unsigned char c : text)
    {
        if (is_letter(c))
        {
            // Add the letter in lowercase: bit 0x20 is the only difference between 'A' and 'a'
            word += static_cast<char>(c | 0x20);
        }
        else if (!word.empty())
        {
            ++counts[word]; // separator after a word: count it (a new word starts at 0)
            word.clear();   // start collecting the next word
        }
        // A separator while `word` is empty (for example two spaces) does nothing.
    }

    // The text may end with a letter, so the last word is not counted yet.
    if (!word.empty())
    {
        ++counts[word];
    }
}
