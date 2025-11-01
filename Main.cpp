#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <string>

// Observer interface: defines the contract for objects that should be notified of changes
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update(const std::string& message) = 0;
};

// Subject interface: defines the contract for objects that can be observed
class ISubject {
public:
    virtual ~ISubject() = default;
    virtual void attach(std::shared_ptr<IObserver> observer) = 0;
    virtual void detach(std::shared_ptr<IObserver> observer) = 0;
    virtual void notify() = 0;
};

// Concrete subject: implements the subject interface and manages observer subscriptions
class NewsAgency : public ISubject {
private:
    std::vector<std::shared_ptr<IObserver>> observers;
    std::string latestNews;

public:
    void attach(std::shared_ptr<IObserver> observer) override {
        observers.push_back(observer);
        std::cout << "[Agency] New observer subscribed.\n";
    }

    void detach(std::shared_ptr<IObserver> observer) override {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
        std::cout << "[Agency] Observer unsubscribed.\n";
    }

    void notify() override {
        std::cout << "[Agency] Sending news to " << observers.size() << " observers...\n";
        for (auto& obs : observers)
            obs->update(latestNews);
    }

    void publishNews(const std::string& news) {
        latestNews = news;
        notify();
    }
};

// Concrete observer: implements the observer interface to receive and react to updates
class NewsReader : public IObserver {
private:
    std::string name;

public:
    explicit NewsReader(std::string n) : name(std::move(n)) {}

    void update(const std::string& message) override {
        std::cout << "[Reader " << name << "] received update: " << message << "\n";
    }
};

// Client code: demonstrates the observer pattern with a news agency and readers
int main() {
    auto agency = std::make_shared<NewsAgency>();

    auto reader1 = std::make_shared<NewsReader>("Alice");
    auto reader2 = std::make_shared<NewsReader>("Bob");
    auto reader3 = std::make_shared<NewsReader>("Charlie");

    agency->attach(reader1);
    agency->attach(reader2);

    agency->publishNews("Breaking: Observer Pattern Simplified!");
    std::cout << "----\n";

    agency->attach(reader3);
    agency->publishNews("Update: C++17 makes memory safer!");
    std::cout << "----\n";

    agency->detach(reader2);
    agency->publishNews("Final: Observer demo complete.");
}
