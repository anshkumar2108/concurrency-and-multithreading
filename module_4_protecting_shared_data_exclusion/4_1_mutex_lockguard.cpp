#include<iostream>
#include<mutex>
#include<thread>
constexpr int kIncrements=1'000'000;
volatile int counter=0;
std::mutex m;
void increment_many(){
    for(int i=0;i<kIncrements;++i){
        {
            //std::lock_guard lock(m);
            counter=counter+1;
        }
    }
}
int main(){
    std::mutex m;
    //Without mutex
    std::thread w1(increment_many);
    std::thread w2(increment_many);
    w1.join();
    w2.join();
    std::cout<<"counter without mutex: "<<counter<<'\n';
    counter=0;
    //With mutex
    std::thread wm1([&]{
        std::lock_guard lock(m);
        increment_many();
    });
    std::thread wm2([&]{
        std::lock_guard lock(m);
        increment_many();
    });
    wm1.join();
    wm2.join();
    std::cout<<"counter with mutex: "<<counter<<'\n';

}