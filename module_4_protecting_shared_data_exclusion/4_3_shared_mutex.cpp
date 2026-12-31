#include<chrono>
#include<thread>
#include<mutex>
#include<shared_mutex>
#include<map>
#include<iostream>
#include<vector>
#include<string>
using namespace std::chrono_literals;
template<typename Mutex, typename ReadLock>
class DnsCache{
    public:
    std::string lookup(const std::string& host)const{
        ReadLock lock(mutex_);//shared_lock: other readers may hold it at the same time.
        std::this_thread::sleep_for(2ms);//Pretend the lookup takes a while
        auto it=entries_.find(host);
        return it==entries_.end()?"<unknown>":it->second;
    }
    void update(const std::string& host,const std::string& ip){
        std::unique_lock lock(mutex_);//Exclusive: waits until every reader has left
        entries_[host]=ip;
    }
    private:
    mutable Mutex mutex_;
    std::map<std::string,std::string>entries_; //guarded by mutex_
};

template<typename Cache>
double benchmark(const char* name){
    Cache cache;
    cache.update("anshkumar.io","10.0.0.1");
    auto start=std::chrono::steady_clock::now();
    {
        std::vector<std::jthread>threads;
        for(int r=0;r<4;++r){
            threads.emplace_back([&]{for(int i=0;i<25;++i)cache.lookup("anshkumar.io");});
        }
        threads.emplace_back([&]{for(int i=0;i<5;++i)cache.update("anshkumar.io","10.0.0.1");});

    }
    std::chrono::duration<double,std::milli>ms=std::chrono::steady_clock::now()-start;
    std::cout<<name<<" "<<ms.count()<<"ms\n";
    return ms.count();

}
int main(){
    benchmark<DnsCache<std::mutex,std::unique_lock<std::mutex>>>("std::mutex");
    benchmark<DnsCache<std::shared_mutex,std::shared_lock<std::shared_mutex>>>("std::shared_mutex");
    //4 readers x 25 lookups x 2ms =200ms, if they take turns, ~ 50ms if they overlap.

}