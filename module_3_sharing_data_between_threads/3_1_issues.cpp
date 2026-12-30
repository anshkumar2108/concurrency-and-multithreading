#include<iostream>
#include<thread>
#include<vector>
constexpr int kIncrements=100'000;

volatile int counter=0;
//stops the compiler from merging millions of increments into +=1'000'000;

void increment_many(){
    for(int i=0;i<kIncrements;++i){
        counter=counter+1;
        //Load, add,store are three steps another thread can slip between.
    }
}
int main(){
    //Readers only always correct
    const std::vector<int>prices{10,20,30,40};
    long long s1=0,s2=0;
    std::thread r1([&]{for(int p:prices)s1+=p;});
    std::thread r2([&]{for(int p:prices)s2+=p;});
    r1.join();
    r2.join();
    std::cout<<"Two readers: "<<s1<<" and "<<s2<<" (always right)\n";

    //Two writers on the same int.
    std::thread w1(increment_many);
    std::thread w2(increment_many);
    w1.join();
    w2.join();
    std::cout<<"Expected: "<<2*kIncrements<<"\n Counter: "<<counter<<'\n';
    return 0;
}