#include<chrono>
#include<thread>
#include<iostream>
void work(int id){
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout<<"Worker "<<id<<"done\n";
}
int main(){
    std::cout<<std::boolalpha;
    std::thread t(work,1);
    std::cout<<"Joinable before join "<<t.joinable()<<"\n";
    t.detach();//blocks until work() returns
    std::cout<<"main continues\n";
    std::cout<<"joinable after join "<<t.joinable()<<'\n';

}