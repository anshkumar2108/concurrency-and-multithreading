#include<mutex>
#include<thread>
#include<vector>
#include<iostream>
#include<chrono>
#include<numeric> 
std::mutex m;
std::vector<int>shared_data; //guarded by m

//Hold the lock only while touching shared state.
void process_batch(){
    std::unique_lock lock(m);
    std::vector<int>local=shared_data;//copy while locked
    lock.unlock(); //Release before the slow part

    long long sum=std::accumulate(local.begin(),local.end(),0LL);// No lock held here
    lock.lock();//Take it back to publish the result.
    shared_data.push_back(static_cast<int>(sum));
}//Destructor unlocks it only if we still own it.


// A function can lock,prepare and hand the still locked mutex to its caller.
std::unique_lock<std::mutex>prepare_and_lock(){
    std::unique_lock lock(m);
    shared_data.push_back(100);
    return lock;//ownership moves out and mutex stays locked
}
int main(){
    std::cout << std::boolalpha;
    shared_data={1,2,3};
    process_batch(); //1,2,3,6
    {
        auto lock=prepare_and_lock();
        std::cout<<"caller owns the lock? "<<lock.owns_lock()<<", items: "<<shared_data.size()<<'\n';
    }//No lock holds the mutex as it is now out of scope.

    //1,2,3,6,100 

    //try_to_lock: don't block if someone else has it.
    std::unique_lock held(m); //mutex taken
    //held.unlock();// Do i own the lock? true at attempt.owns_lock()
    std::thread t([]{
        std::unique_lock attempt(m,std::try_to_lock);//Special constructor. It is a tag.
        //Tells whether you own the lock or not.
        //If std::try_to_lock not used then it will be in deadlock as held has the lock so we are not releasing it so it will wait forever
        std::cout<<"Do I own the lock? "<<attempt.owns_lock()<<'\n';
    });
    t.join();
    held.unlock();

    //std::defer_lock(): construct unlocked, lock later. Classic use: lock 2 mutexes together.
    std::mutex a,b;
    std::unique_lock la(a,std::defer_lock);
    std::unique_lock lb(b,std::defer_lock);
    {
        std::unique_lock lc(a);
        std::cout<<lc.owns_lock()<<'\n';
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    std::lock(la,lb);//deadlock free acquisition of both(C++17: just use std::scoped_lock);
    std::cout<<"Owns a? "<<la.owns_lock()<<" Owns b? "<<lb.owns_lock()<<'\n';
    //std::adopt_lock is just opposite:"I already locked it just take the ownership.";

    //The price of flexibility
    std::cout<<"sizeof(lock_guard)= "<<sizeof(std::lock_guard<std::mutex>)
    <<"\nsizeof(unique_lock)= "<<sizeof(std::unique_lock<std::mutex>)<<'\n';
    


}