#include<iostream>
#include<chrono>
#include<thread>
#include<atomic>
#include <cmath>
using namespace std::chrono_literals;
using Clock=std::chrono::steady_clock;
double ms_since(Clock::time_point start){
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
double sum_of_sines(long long begin, long long end){
    double sum=0;
    for(long long i=begin;i<end;++i)sum+=std::sin(static_cast<double>(i));
    return sum;
}
int main(){
    //Seperation
    std::atomic done{false};//std::atomic - a bool that 2 threads can safely share.
    std::thread worker([&]->void{
        std::this_thread::sleep_for(1200ms);//Pretend a long download or long computation.
        done=true;
    });
    while(!done){
        std::cout<<"UI: still responsive...\n";
        std::this_thread::sleep_for(300ms);
    };
    worker.join();
    std::cout<<"UI: Worker finished\n\n";

    //Parallelism
    constexpr long long N=40'000'000;
    //1 thread
    auto start=Clock::now();
    double serial =sum_of_sines(0,N);
    std::cout<<"1 Thread: "<<ms_since(start)<<" ms(sum "<<serial<<")\n";
    //2 threads
    start=Clock::now();
    double left=0;
    std::thread helper([&]->void {left=sum_of_sines(0,N/2);});
    double right=sum_of_sines(N/2,N);//Main thread does the other half;
    helper.join();
    std::cout<<"2 Threads: "<<ms_since(start)<<"ms (sum "<<left+right<<")\n\n";
    //3 threads
    start=Clock::now();
    double left1=0;
    double middle=0;
    std::thread helper1([&]->void {left1=sum_of_sines(0,N/3);});
    std::thread helper2([&]->void {middle=sum_of_sines(N/3,2*N/3);});
    double right1=sum_of_sines(2*N/3,N);//Main thread does the other half;
    helper1.join();
    helper2.join();
    std::cout<<"3 Threads: "<<ms_since(start)<<"ms (sum "<<left1+right1+middle<<")\n\n";
    return 0;
}