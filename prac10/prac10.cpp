#include <iostream>
#include <string>
#include <fstream>

using namespace std;

enum class Priority { Low, Medium, High };

struct Task {
    int id;
    string title;
    Priority priority;
    string dueDate;
    string tag;

    void display() const {
        cout << "[" << id << "] " << title 
             << " | P: " << (int)priority 
             << " | Date: " << dueDate 
             << " | Tag: #" << tag << endl;
    }
};

struct Node {
    Task data;
    Node* next;
    Node(const Task& task) : data(task), next(nullptr) {}
};

class ITaskSpecification {
public:
    virtual bool isSatisfied(const Task& task) const = 0;
    virtual ~ITaskSpecification() = default;
};

class TagSpecification : public ITaskSpecification {
    string tag;
public:
    TagSpecification(const string& t) : tag(t) {}
    bool isSatisfied(const Task& task) const override { return task.tag == tag; }
};

class PrioritySpecification : public ITaskSpecification {
    Priority priority;
public:
    PrioritySpecification(Priority p) : priority(p) {}
    bool isSatisfied(const Task& task) const override { return task.priority == priority; }
};

class DateSpecification : public ITaskSpecification {
    string date;
public:
    DateSpecification(const string& d) : date(d) {}
    bool isSatisfied(const Task& task) const override { return task.dueDate == date; }
};

class ITaskRepository {
public:
    virtual void add(const Task& task) = 0;
    virtual void remove(int id) = 0;
    virtual void update(int id, const Task& newTask) = 0;
    virtual Node* getHead() const = 0;
    virtual ~ITaskRepository() = default;
};

class LinkedListRepository : public ITaskRepository {
private:
    Node* head;
public:
    LinkedListRepository() : head(nullptr) {}

    ~LinkedListRepository() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void add(const Task& task) override {
        Node* newNode = new Node(task);
        if (!head) {
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
    }

    void remove(int id) override {
        if (!head) return;
        if (head->data.id == id) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        Node* curr = head;
        while (curr->next && curr->next->data.id != id) {
            curr = curr->next;
        }
        if (curr->next) {
            Node* temp = curr->next;
            curr->next = curr->next->next;
            delete temp;
        }
    }

    void update(int id, const Task& newTask) override {
        Node* curr = head;
        while (curr) {
            if (curr->data.id == id) {
                curr->data = newTask;
                return;
            }
            curr = curr->next;
        }
    }

    Node* getHead() const override { return head; }
};

class TaskManager {
private:
    ITaskRepository* repo;
public:
    TaskManager(ITaskRepository* r) : repo(r) {}

    void addTask(int id, string title, Priority p, string date, string tag) {
        repo->add({id, title, p, date, tag});
    }

    void removeTask(int id) {
        repo->remove(id);
    }

    void updateTask(int id, string title, Priority p, string date, string tag) {
        repo->update(id, {id, title, p, date, tag});
    }

    void findBySpecification(const ITaskSpecification& spec) const {
        Node* curr = repo->getHead();
        while (curr) {
            if (spec.isSatisfied(curr->data)) {
                curr->data.display();
            }
            curr = curr->next;
        }
    }

    void displayAll() const {
        Node* curr = repo->getHead();
        while (curr) {
            curr->data.display();
            curr = curr->next;
        }
    }

    void save(const string& filename) const {
        ofstream file(filename);
        Node* curr = repo->getHead();
        while (curr) {
            file << curr->data.id << "," << curr->data.title << "," 
                 << (int)curr->data.priority << "," << curr->data.dueDate 
                 << "," << curr->data.tag << "\n";
            curr = curr->next;
        }
        file.close();
    }

    void load(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) return;
        int id, prio;
        string title, date, tag;
        string comma;
        while (file >> id) {
            file.ignore();
            getline(file, title, ',');
            file >> prio;
            file.ignore();
            getline(file, date, ',');
            getline(file, tag);
            repo->add({id, title, static_cast<Priority>(prio), date, tag});
        }
        file.close();
    }
};

int main() {
    LinkedListRepository repo;
    TaskManager manager(&repo);

    manager.addTask(1, "Task One", Priority::High, "2026-05-01", "work");
    manager.addTask(2, "Task Two", Priority::Low, "2026-05-02", "home");

    cout << "All tasks:" << endl;
    manager.displayAll();

    cout << "\nSearch Tag 'work':" << endl;
    TagSpecification workSpec("work");
    manager.findBySpecification(workSpec);

    manager.save("tasks.txt");

    return 0;
}
