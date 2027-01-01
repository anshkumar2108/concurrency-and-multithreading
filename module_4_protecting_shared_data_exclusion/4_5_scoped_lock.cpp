#include<thread>
#include<mutex>
#include<iostream>
constexpr bool DEMO_DEADLOCK=false;
struct Account{
    std::mutex m;
    long long balance=1'000'000;// guarded by m

};
void transfer_naive(Account& from,Account& to, int amount){
    std::lock_guard lock_from(from.m);
    std::lock_guard lock_to(from.m);//Thread 1-> a then b, Thread 2-> b then a!! Deadlock
    from.balance-=amount;
    to.balance+=amount;
}

void transfer_safe(Account& from, Account& to,int amount){
    std::scoped_lock lock(from.m,to.m);//Either both captured or nothing so no deadlock
    from.balance-=amount;
    to.balance+=amount;
}
int main(){
    Account a,b;
    auto transfer=DEMO_DEADLOCK?transfer_naive:transfer_safe;
    //On DEMO_DEADLOCK true the program freezes as both thread holds mutex of from and to and deadlock state.
    std::thread t1([&]{for(int i=0;i<1'000'000;++i)transfer(a,b,1);});
    std::thread t2([&]{for(int i=0;i<1'000'000;++i)transfer(b,a,1);});
    t1.join();
    t2.join();
    std::cout<<"a= "<<a.balance<<"\nb= "<<b.balance<<"\nTotal balance= "<<a.balance+b.balance<<'\n';

}
