// OpenMP word count: multiple threads of one process count different parts of the text
// Usage: wordcount_openmp <input-file>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <omp.h>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "wordcount.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "usage: wordcount_openmp <input-file>\n";
        return 1;
    }

    // Step 1: read the whole file into memory with one thread
    const double t0 = omp_get_wtime(); // current time in seconds
    std::string text;                  // variable to hold all bytes of the file
    if (!read_file(argv[1], text))
    {
        std::cerr << "error: cannot read file: " << argv[1] << '\n';
        return 1;
    }

    // Step 2: decide where each part of the text starts
    const double t1 = omp_get_wtime();
    const std::size_t parts = omp_get_max_threads(); // one part per thread

    std::vector<std::size_t> start(parts + 1);
    start[parts] = text.size();

    for (std::size_t p = 1; p < parts; ++p)
    {
        std::size_t pos = text.size() * p / parts; // cut into equal pieces
        // If the cut is inside a word, move it right until the word is over
        while (pos < text.size() && is_letter(text[pos]))
        {
            ++pos;
        }
        start[p] = pos;
    }

    // Step 3: count, all threads at the same time
    // One empty map per part. They are created here, before the threads start.
    std::vector<Counts> partial(parts);

#pragma omp parallel for schedule(static, 1)
    for (std::size_t p = 0; p < parts; ++p)
    {
        // A view of one part: only an address and a length, the text is not copied
        const std::string_view chunk = std::string_view(text).substr(start[p], start[p + 1] - start[p]);

        // Only this iteration touches partial[p], so there is no race condition
        count_words(chunk, partial[p]);
    } // all threads wait here until every one of them is done

    // Step 4: add all maps into one map, with one thread
    const double t2 = omp_get_wtime();
    Counts counts; // final result
    for (const Counts &map : partial)
    {
        for (const auto &[word, count] : map)
        {
            counts[word] += count; // a missing word starts at 0
        }
    }

    // Step 5: sort by word and print with one thread
    const double t3 = omp_get_wtime();
    // A hash map has no order, so copy the pairs into an array and sort it
    std::vector<std::pair<std::string, std::uint64_t>> sorted(counts.begin(), counts.end());
    std::sort(sorted.begin(), sorted.end());

    std::uint64_t total = 0; // number of all words, including repeats
    for (const auto &[word, count] : sorted)
    {
        std::cout << word << ' ' << count << '\n'; // the result goes to stdout
        total += count;
    }
    std::cout.flush();
    const double t4 = omp_get_wtime();

    // Timings go to stderr, so they do not mix with the result
    std::cerr << "words=" << total << " unique=" << sorted.size()
              << " read_s=" << t1 - t0
              << " count_s=" << t2 - t1
              << " merge_s=" << t3 - t2
              << " output_s=" << t4 - t3 << '\n';
    return 0;
}
