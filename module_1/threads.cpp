#include <chrono>
#include <vector>
#include <iostream>
#include <thread>
void burn(unsigned long long iterations)
{
    volatile unsigned long long sink = 0; // volatile stops optimizer from deleting the loop.
    for (unsigned long long i = 0; i < iterations; ++i)
    {
        sink = sink + i;
    }
}
double run_with_threads(unsigned thread_count, unsigned long long total_work)
{
    auto start = std::chrono::steady_clock::now();
    std::vector<std::thread> threads;
    threads.reserve((thread_count));
    for (unsigned i = 0; i < thread_count; ++i)
    {
        threads.emplace_back(burn, total_work / thread_count);
    }
    for (auto &t : threads)
        t.join();
    std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
    return elapsed.count();
}
int main()
{
    // No promise for who prints first
    std::thread a([] -> void
                  {for(int i=0;i<1000;++i)std::cout<<'A'; });
    std::thread b([] -> void
                  {for(int i=0;i<1000;++i)std::cout<<'B'; });
    a.join();
    b.join();
    std::cout << "\n\n";

    // How much parallelism at play?
    unsigned hw = std::thread::hardware_concurrency(); // A hint may be 0 if unknown.
    std::cout << "Hardware concurrency():" << hw << "\n";
    if (hw == 0)
        hw = 2;
    constexpr unsigned long long total_work = 400'000'000;
    for (unsigned n = 1; n <= hw * 4; n *= 2)
        std::cout << n << "thread(s): " << run_with_threads(n, total_work) << " ms\n";
}