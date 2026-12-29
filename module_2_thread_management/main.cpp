#include<iostream>
#include<thread>
#include<memory>      // unique_ptr, make_unique
#include<string>      // std::string
#include<functional>  // std::ref
void hello(){std::cout<<"Hello from a plain function\n";}

struct BackgroundObject{
    void operator()()const{std::cout<<"Hello from a function object.\n";}
};
struct Greeter{
    void greet(const std::string& name)const{
        std::cout<<"Hello "<<name<<" from a member function\n";
    }
};
void add_one(int&value){++value;}
void take_ownership(std::unique_ptr<int>p){std::cout<<"worker now owns "<<*p<<'\n';}
int main(){
    std::cout<<"main thread id: "<<std::this_thread::get_id()<<'\n';
    // A function
    std::thread t1(hello);
    t1.join();

    //A function object. Careful: std::thread t(BackgroundTask()); " is the most vexing parse"
    std::thread t2{BackgroundObject{}};
    t2.join();

    //A lambda
    std::thread t3([]->void {std::cout<<"Hello from lambda, id "<<std::this_thread::get_id()<<'\n';});
    t3.join();

    // A member function member pointer, then the object then the arguments.
    Greeter g;
    std::thread t4(&Greeter::greet,&g,std::string("Ansh"));
    t4.join();

    //Arguments are copied. To pass a reference use std::ref
    int counter=0;
    //std::thread bad(add_one,counter); wont compile: a copy cant bind to int&
    std::thread t5(add_one,std::ref(counter));
    t5.join();
    std::cout<<"counter after add_one: "<<counter<<'\n';

    //Move only arguments must be moved in 
    auto p=std::make_unique<int>(42);
    std::thread t6(take_ownership,std::move(p));
    t6.join();
    std::cout<<"p is in main now "<<(p?"still set":"empty(it moved into the thread)")<<'\n';

}
