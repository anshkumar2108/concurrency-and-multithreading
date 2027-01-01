#include<thread>
#include<mutex>
#include<iostream>
#include<vector>
#include<chrono>
//Code smell: Public functions lock and one calls the another.

class AccountWithRecursiveMutex{
    public:
    void deposit(int amount){
        std::lock_guard lock(m_);
        balance_+=amount;
    }
    void deposit_with_bonus(int amount){
        std::lock_guard lock(m_);
        deposit(amount);// locks m_ again on the same thread: only OK because its recursive.
        balance_+=amount/10;
    }
    int balance()const{
        std::lock_guard lock(m_);
        return balance_;
    }
    private:
    mutable std::recursive_mutex m_;
    int balance_=0;
};
//The fix: public functions lock. private "_locked" helpers assume the lock is already held.
class Account{
    public:
    void deposit(int amount){
        std::lock_guard lock(m_);
        deposit_locked(amount);
    }
    void deposit_with_bonus(int amount){
        std::lock_guard lock(m_);
        deposit_locked(amount);
        deposit_locked(amount/10);
    }
    int balance()const{
        std::lock_guard lock(m_);
        return balance_;
    }
    private:
    void deposit_locked(int amount){balance_+=amount;}//Precondition: m_ is held
    mutable std::mutex m_;
    int balance_=0;
};

template<typename A>
int hammer(){
    A account;
    auto start=std::chrono::steady_clock::now();
    {
        std::vector<std::jthread>ts;
        for(int t=0;t<4;++t){
            ts.emplace_back([&]{for(int i=0;i<10000;++i)account.deposit_with_bonus(10);});
        }
    }
    std::chrono::duration<double,std::milli> ms=std::chrono::steady_clock::now()-start;
    std::cout<<"Time taken by: "    <<ms.count()<<'\n';
    return account.balance();
}
int main(){
    std::cout<<"Recursive Mutex version: "<<hammer<AccountWithRecursiveMutex>()<<'\n';
    std::cout<<"Mutex version: "<<hammer<Account>()<<'\n';
}
