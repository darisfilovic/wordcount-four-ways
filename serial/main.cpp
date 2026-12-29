// Sequential word count: the baseline for the OpenMP, MPI, Hadoop and Spark versions.
// Usage: wordcount_serial <input-file>
// Result goes to stdout ("word count", sorted by word). Statistics go to stderr.

#include <algorithm>     // std::sort
#include <chrono>        // std::chrono::steady_clock, to measure time
#include <cstdint>       // std::uint64_t, a 64-bit unsigned integer
#include <filesystem>    // std::filesystem::is_regular_file
#include <fstream>       // std::ifstream, to read files
#include <iostream>      // std::cout (stdout) and std::cerr (stderr)
#include <string>        // std::string
#include <unordered_map> // std::unordered_map, a hash map
#include <utility>       // std::pair
#include <vector>        // std::vector, a resizable array

#include "wordcount.hpp"

using Clock = std::chrono::steady_clock;                       // a clock that never jumps back

// Reads the whole file into `out`. Returns false if that is not possible.
// `const std::string&` = no copy, read only, `std::string&` = we may change the caller's string.
static bool read_file(const std::string &path, std::string &out)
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

// Seconds between two moments.
static double seconds_between(Clock::time_point start, Clock::time_point end)
{
    return std::chrono::duration<double>(end - start).count();
}

int main(int argc, char **argv)
{
    // argc = number of arguments, argv = the arguments; argv[0] is the program name.
    if (argc != 2)
    {
        std::cerr << "usage: wordcount_serial <input-file>\n";
        return 1;
    }

    // Phase 1: read the file.
    const auto t0 = Clock::now();
    std::string text;
    if (!read_file(argv[1], text))
    {
        std::cerr << "error: cannot read file: " << argv[1] << '\n';
        return 1;
    }

    // Phase 2: count the words
    const auto t1 = Clock::now();
    Counts counts;
    count_words(text, counts);

    // Phase 3: sort and print
    const auto t2 = Clock::now();
    // Copy the (word, count) pairs into a vector, because a hash map has no order
    std::vector<std::pair<std::string, std::uint64_t>> sorted(counts.begin(), counts.end());
    std::sort(sorted.begin(), sorted.end()); // pairs compare by word first

    std::uint64_t total = 0; // number of all words, including repeats
    // `[word, count]` unpacks one pair into two names
    for (const auto &[word, count] : sorted)
    {
        std::cout << word << ' ' << count << '\n'; // '\n', not std::endl (which flushes)
        total += count;
    }
    std::cout.flush(); // make sure the output is written before we stop the timer
    const auto t3 = Clock::now();

    // Statistics go to stderr, so they do not mix with the result
    std::cerr << "words=" << total << " unique=" << sorted.size()
              << " read_s=" << seconds_between(t0, t1)
              << " count_s=" << seconds_between(t1, t2)
              << " output_s=" << seconds_between(t2, t3) << '\n';
    return 0;
}
