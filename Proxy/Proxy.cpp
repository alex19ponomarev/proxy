#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <chrono>

namespace fs = std::filesystem;


class UserRepository {
public:
    UserRepository(const std::string& filename) : filename_(filename) {}

    void addUser(const std::string& userData) {
        std::ofstream ofs(filename_, std::ios::app);
        if (ofs) {
            ofs << userData << std::endl;
        }
        else {
            std::cerr << "Не удалось открыть файл для записи." << std::endl;
        }
    }

private:
    std::string filename_;
};


class Proxy {
public:
    Proxy(const std::string& filename) : filename_(filename) {}

    bool isDataStale(const std::chrono::file_clock::time_point& cacheTime) {
        try {
            auto ftime = fs::last_write_time(filename_);
           
            return ftime != cacheTime;
        }
        catch (const fs::filesystem_error& e) {
           
            return true;
        }
    }

    void fetchData(const std::chrono::file_clock::time_point& cacheTime) {
        if (isDataStale(cacheTime)) {
            std::cout << "Кэш устарел — нужно обновить данные" << std::endl;
            
        }
        else {
            std::cout << "Данные актуальны" << std::endl;
        }
    }

private:
    std::string filename_;
};

int main() {
    std::string filename = "users.txt";

   
    UserRepository repo(filename);
    repo.addUser("Ivan, 30");

    
    auto cacheTime = fs::last_write_time(filename);

   
    Proxy proxy(filename);
    proxy.fetchData(cacheTime);

    return 0;
}