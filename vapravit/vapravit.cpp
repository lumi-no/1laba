
#include <algorithm>
#include <cctype>
#include <cstring>   // std::memcpy
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace cfg {

    constexpr double kPi = 3.14159265358979323846;
    constexpr std::size_t kDefaultSize = 10;

    inline void log(const std::string& msg) {
        std::cout << "LOG: " << msg << '\n';
    }

    inline std::string trim(std::string s) {
        const auto is_space = [](unsigned char c) { return std::isspace(c) != 0; };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(),
            [&](unsigned char c) { return !is_space(c); }));
        s.erase(std::find_if(s.rbegin(), s.rend(),
            [&](unsigned char c) { return !is_space(c); }).base(), s.end());
        return s;
    }


    inline std::map<std::string, std::string> parseKeyValueList(const std::string& text) {
        std::map<std::string, std::string> out;
        std::istringstream iss(text);
        std::string token;
        while (std::getline(iss, token, ',')) {
            const std::string::size_type pos = token.find('=');
            if (pos == std::string::npos) {
                out[trim(token)] = std::string();
            }
            else {
                std::string key = trim(token.substr(0, pos));
                std::string val = trim(token.substr(pos + 1));
                out[key] = val;
            }
        }
        return out;
    }

    inline std::map<std::string, std::string> loadConfigOrDefault(const std::string& path) {
        std::ifstream in(path.c_str());
        if (!in) {
            return parseKeyValueList("mode=x,retry=3");
        }
        std::ostringstream oss;
        oss << in.rdbuf();
        return parseKeyValueList(oss.str());
    }

    template <class T>
    inline T sqr(const T& x) { return x * x; }

} // namespace cfg

struct User {
    std::string name;
    int age;
    std::string city;
    User() : age(0) {}
};

inline std::string formatUser(const User& u) {
    return u.name + " - age: " + std::to_string(u.age) + " - city: " + u.city;
}

class Base {
public:
    virtual ~Base() {}
    virtual void run() { std::cout << "base\n"; }
};

class Derived : public Base {
public:
    virtual ~Derived() {}
    void run() { std::cout << "derived\n"; }
};


std::unique_ptr<Base> make(bool pick_base) {
    if (pick_base) {
        return std::unique_ptr<Base>(new Base());
    }
    return std::unique_ptr<Base>(new Derived());
}

std::vector<int> makeSquaredVector(int x, int y, std::vector<int> z = std::vector<int>()) {
    z.push_back(x);
    z.push_back(y);
    for (std::size_t i = 0; i < z.size(); ++i) {
        z[i] = cfg::sqr(z[i]);
    }
    return z;
}

std::size_t copyToBuffer(char* dst, std::size_t capacity, const std::string& s) {
    if (capacity == 0) return 0;
    const std::size_t n = std::min(capacity - 1, s.size());
    std::memcpy(dst, s.data(), n);
    dst[n] = '\0';
    return n;
}

int sumVector(const std::vector<int>& v) {
    return std::accumulate(v.begin(), v.end(), 0);
}

int main(int argc, char** argv) {
    using namespace cfg;

    try {
        std::vector<int> v1(kDefaultSize);
        std::iota(v1.begin(), v1.end(), 1);
        std::vector<int> v2 = v1;

        const int s = sumVector(v1);

        const std::vector<int> a = makeSquaredVector(1, 2);
        const std::vector<int> b = makeSquaredVector(3, 4);
        const std::vector<int> c = makeSquaredVector(5, 6);

        std::sort(v1.begin(), v1.end(), std::greater<int>());
        std::sort(v2.begin(), v2.end());

        const std::string datafile = "data.txt";
        const std::map<std::string, std::string> cfg_map = loadConfigOrDefault(datafile);

        std::string mode = "x";
        if (argc > 1) {
            mode = argv[1];
        }
        else {
            std::map<std::string, std::string>::const_iterator it = cfg_map.find("mode");
            if (it != cfg_map.end() && !it->second.empty()) {
                mode = it->second;
            }
        }

        if (mode == "x" || mode == "y" || mode == "z") {
            std::cout << "MODE: " << mode
                << " | SUM=" << s
                << " | v1.len=" << v1.size()
                << " | v2.len=" << v2.size()
                << " | pi=" << kPi
                << '\n';
        }
        else {
            std::cout << "UNKNOWN MODE\n";
        }


        std::unique_ptr<Base> obj = make((v1.front() % 2) == 0);
        obj->run();

        char small[8];
        copyToBuffer(small, sizeof(small), "0123456789abcdef");
        std::cout << "buf=" << small << '\n';

        const int a_val = 3;
        const int r = sqr(a_val + 1);
        std::cout << "sqr(a+1)=" << r << '\n';

        std::cout << "Final: "
            << "sum=" << s
            << " | xyz=" << a.size() << ',' << b.size() << ',' << c.size()
            << " | file=" << datafile
            << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    catch (...) {
        std::cerr << "unknown error\n";
        return 1;
    }

    std::cout << "done\n";
    return 0;
}