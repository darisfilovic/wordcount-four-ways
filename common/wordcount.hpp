// Code shared by all C++ word count versions
#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <string_view>   // std::string_view
#include <cstddef>       // std::size_t
#include <filesystem>    // std::filesystem::is_regular_file
#include <fstream>       // std::ifstream

using Counts = std::unordered_map<std::string, std::uint64_t>;

// Reads the whole file into `out`. Returns false if that is not possible.
// `const std::string&` = no copy, read only, `std::string&` = we may change the caller's string.
inline bool read_file(const std::string &path, std::string &out)
{
    // Reject missing files and directories
    if (!std::filesystem::is_regular_file(path))
    {
        return false;
    }

    // Opens in binary mode: give us the bytes exactly as they are on disk
    std::ifstream in(path, std::ios::binary);
    if (!in)
    { // opening failed, for example no permission
        return false;
    }

    // Find the file size: jump to the end and ask for the current position.
    in.seekg(0, std::ios::end);
    const std::streamoff size = in.tellg();
    in.seekg(0, std::ios::beg); // jump back to the start
    if (size < 0)
    {
        return false;
    }

    // Make the string big enough, then read everything with one call.
    out.resize(static_cast<std::size_t>(size)); // static_cast = explicit type conversion
    in.read(out.data(), size);                  // out.data() = address of the first character
    return static_cast<bool>(in);               // true only if the read succeeded
}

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
