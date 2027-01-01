#include<mutex>
#include<vector>
#include<iostream>
#include<thread>
#include<chrono>
std::mutex m;
volatile long long total=0;//guarded by m
constexpr int elements=100'000'000;
void lock_around_total(std::vector<int>&v,size_t begin,size_t end){
    long long t=0;
    for(size_t i=begin;i<end;++i){
        t+=v[i];
    }
    std::lock_guard lock(m);
    total+=t;
}
void lock_around_everything(std::vector<int>&v,size_t begin,size_t end){
    std::lock_guard lock(m);
    for(size_t i=begin;i<end;++i){
        total+=v[i];
    }
}
void lock_around_forloop(std::vector<int>&v,size_t begin,size_t end){
    for(size_t i=begin;i<end;++i){
        std::lock_guard lock(m);
        total+=v[i];
    }
}
int main(){

    std::vector<int>v(elements,1);
    {//Lock around total variable only at last
        auto start=std::chrono::steady_clock::now();
        std::thread t1{[&]{lock_around_total(v,0,elements);}};
        t1.join();
        std::chrono::duration<double,std::milli>ms=std::chrono::steady_clock::now()-start;
        std::cout<<"Time taken while lock around total variable only: "<<ms.count()<<" total: "<<total<<'\n';
    }
    total=0LL;
    {//Lock arount the function start entire for loop at once
        auto start=std::chrono::steady_clock::now();
        std::thread t1{[&]{lock_around_everything(v,0,elements);}};
        t1.join();
        std::chrono::duration<double,std::milli>ms=std::chrono::steady_clock::now()-start;
        std::cout<<"Time taken while lock around everything: "<<ms.count()<<" total: "<<total<<'\n';
    }
    total=0LL;
    {//Lock around every iteration inside for loop
        auto start=std::chrono::steady_clock::now();
        std::thread t1{[&]{lock_around_forloop(v,0,elements);}};
        t1.join();
        std::chrono::duration<double,std::milli>ms=std::chrono::steady_clock::now()-start;
        std::cout<<"Time taken while lock around every iteration of for loop: "<<ms.count()<<" total: "<<total<<'\n';
    }

}

/*
Time taken while lock around total variable only: 50.606 total: 100000000
Time taken while lock around everything: 184.138 total: 100000000
Time taken while lock around every iteration of for loop: 1474.43 total: 100000000
*/