#include<chrono>
#include<vector>
#include<thread>
#include<iostream>

using namespace std::chrono_literals;
constexpr bool DEMO_TERMINATE=true;

class ThreadGuard{//After c++20 jthread is used instead of threadguard.
    public:
    explicit ThreadGuard(std::thread& t): t_(t){}
    ~ThreadGuard(){
        if(t_.joinable())t_.join();
    }
    ThreadGuard(const ThreadGuard&)=delete;
    ThreadGuard &operator=(const ThreadGuard&)=delete;
    private:
    std::thread& t_;
};

//std::thread is move only: returning one by value returns the ownership to the caller.
std::thread make_worker(int id){
    return std::thread([id]{std::cout<<"worker: "<<id<<"running.\n";});//Return value optimization takes place and directly ownership is transfered.as we are just returning the value so it dont make a copy.
}

int main(){
    std::cout<<std::boolalpha;
    //join(), wait for completion. A thread can be joined only once.
    std::thread t1([]{
        std::this_thread::sleep_for(800ms);
        std::cout<<"t1 done\n";
    });
    std::cout<<"t1 joinable before join: "<<t1.joinable()<<'\n';
    t1.join();
    std::cout<<"t1 joinable after join: "<<t1.joinable()<<'\n';

    //Forgot to join -> std::terminate();
    if(DEMO_TERMINATE){
        try{
            std::thread oops([]{std::cout<<"Hello oops process.\n";});
        }catch(...){
            std::cout<<"Ah huh!\n";
        }
        /*
        main:  create oops → reach } → terminate → print message → abort
        oops:                 start .......... print "Hello oops" ↑
*/
        //oops.detach();
        //std::cout<<"Hello"; this will not get printed it will be aborted.  
        //std::terminate() is not an exception. 
    }

    //Exception safety: guard joins even when exception unwinds the stack.
    try{
        std::thread t2([]{std::cout<<"t2 working\n";});
        ThreadGuard guard(t2);
        throw std::runtime_error("something failed after launching t2");
    }catch(const std::exception& e){
        std::cout<<"caught: "<<e.what()<<"(and t2 was still joined)\n";
    }

    //C++20 std::jthread does the joining for you.
    {
        std::jthread t3([]{std::cout<<"jthread t3 is working\n";});

    }//Joined here automatically.
    //Threads can live inside containers because they are movable 
    std::vector<std::thread>workers;
    for(int i=0;i<3;++i)workers.push_back(make_worker(10+i));//Move the result of make_worker into the vector
    for(auto& w:workers)w.join();

    //detach(): fire and forget. The thread must not touch anything that can die before it does
    std::thread daemon([]{/*a background log flusher*/});
    daemon.detach();
    std::cout<<"daemon joinable after detach? "<<daemon.joinable()<<'\n'; 
}