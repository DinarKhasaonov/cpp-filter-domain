#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include <string_view>
#include <vector>
#include <cassert>
#include <cstdlib>

using namespace std;

// ------------------ Domain ------------------

class Domain {
public:
    Domain() = default;

    explicit Domain(const std::string& s) {
        reversed_.reserve(s.size() + 1);
        reversed_.assign(s.rbegin(), s.rend());
        reversed_.push_back('.');
    }

    const std::string& Reversed() const noexcept { return reversed_; }

    bool operator==(const Domain& other) const noexcept {
        return reversed_ == other.reversed_;
    }

    bool IsSubdomain(const Domain& other) const noexcept {
        return StartsWith(reversed_, other.reversed_);
    }

private:
    std::string reversed_;

    static bool StartsWith(std::string_view s, std::string_view prefix) noexcept {
        return s.size() >= prefix.size()
            && std::equal(prefix.begin(), prefix.end(), s.begin());
    }
};

static bool StartsWith(std::string_view s, std::string_view prefix) {
    return s.size() >= prefix.size()
        && std::equal(prefix.begin(), prefix.end(), s.begin());
}



std::vector<Domain> ReadDomains(std::istream& in, size_t count) {
    std::vector<Domain> res;
    res.reserve(count);
    std::string line;
    for (size_t i = 0; i < count; ++i) {
        std::getline(in, line);
        if (line.empty()) { --i; continue; }  
        res.emplace_back(line);
    }
    return res;
}

template <typename Number>
Number ReadNumberOnLine(istream& input) {
    string line;
    getline(input, line);
    Number num{};
    std::istringstream iss(line);
    iss >> num;
    return num;
}

// ------------------ DomainChecker ------------------

class DomainChecker {
public:
    template <typename It>
    DomainChecker(It first, It last) {
        forbidden_rev_.reserve(distance(first, last));
        for (It it = first; it != last; ++it) {
            forbidden_rev_.push_back(it->Reversed());
        }
        sort(forbidden_rev_.begin(), forbidden_rev_.end());
        std::vector<std::string> compacted;
        compacted.reserve(forbidden_rev_.size());
        for (const auto& cur : forbidden_rev_) {
            if (compacted.empty() || !StartsWith(cur, compacted.back())) {
                compacted.push_back(cur);
            }
        }
        forbidden_rev_.swap(compacted);
    }

    bool IsForbidden(const Domain& d) const {
        const std::string& q = d.Reversed();
        auto it = upper_bound(forbidden_rev_.begin(), forbidden_rev_.end(), q);
        if (it == forbidden_rev_.begin()) return false;
        --it;
        return StartsWith(q, *it);
    }

private:
    std::vector<std::string> forbidden_rev_;
};

// ------------------ Tests (на чистом assert) ------------------

static void TestDomainConstructAndEq() {
    Domain a("gdz.ru");
    Domain b("gdz.ru");
    Domain c("gdz.com");
    assert(a == b);
    assert(!(a == c));
}

static void TestIsSubdomainBasic() {
    Domain gdz("gdz.ru");
    assert(Domain("gdz.ru").IsSubdomain(gdz));
    assert(Domain("m.gdz.ru").IsSubdomain(gdz));
    assert(!Domain("freegdz.ru").IsSubdomain(gdz));

    Domain tld("com");
    assert(Domain("maps.com").IsSubdomain(tld));
    assert(Domain("com").IsSubdomain(tld));
    assert(!Domain("company.org").IsSubdomain(tld));
}

static void TestReadDomains() {
    std::istringstream in(
        "gdz.ru\n"
        "maps.me\n"
        "m.gdz.ru\n"
    );
    auto v = ReadDomains(in, 3);
    assert(v.size() == 3u);
    assert(Domain("gdz.ru") == v[0]);
    assert(Domain("maps.me") == v[1]);
    assert(Domain("m.gdz.ru") == v[2]);
}

static void TestCheckerCompression() {
    std::vector<Domain> banned = {Domain("gdz.ru"), Domain("m.gdz.ru"), Domain("com")};
    DomainChecker chk(banned.begin(), banned.end());

    assert(chk.IsForbidden(Domain("gdz.ru")));
    assert(chk.IsForbidden(Domain("m.gdz.ru")));
    assert(chk.IsForbidden(Domain("alg.m.gdz.ru")));
    assert(chk.IsForbidden(Domain("maps.com")));
    assert(!chk.IsForbidden(Domain("maps.ru")));
    assert(!chk.IsForbidden(Domain("freegdz.ru")));
}

static void TestSampleFromStatement() {
    std::vector<Domain> banned = {Domain("gdz.ru"), Domain("maps.me"), Domain("m.gdz.ru"), Domain("com")};
    DomainChecker chk(banned.begin(), banned.end());

    struct Q { const char* s; bool bad; } queries[] = {
        {"gdz.ru", true},
        {"gdz.com", true},
        {"m.maps.me", true},
        {"alg.m.gdz.ru", true},
        {"maps.com", true},
        {"maps.ru", false},
        {"gdz.ua", false},
    };
    for (auto& q : queries) {
        assert(chk.IsForbidden(Domain(q.s)) == q.bad);
    }
}

static void Tests() {
    TestDomainConstructAndEq();
    TestIsSubdomainBasic();
    TestReadDomains();
    TestCheckerCompression();
    TestSampleFromStatement();
    
}

// ------------------ main ------------------

int main() {
    Tests();  // запускаем тесты перед основным вводом/выводом

    const std::vector<Domain> forbidden_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    DomainChecker checker(forbidden_domains.begin(), forbidden_domains.end());

    const std::vector<Domain> test_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    for (const Domain& domain : test_domains) {
        cout << (checker.IsForbidden(domain) ? "Bad"sv : "Good"sv) << endl;
    }
}
