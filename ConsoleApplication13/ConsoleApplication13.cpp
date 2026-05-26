#include <iostream>
#include <cstring>
#include <cassert>
#pragma warning(disable:4996)
using namespace std;

class Worker {
private:
    int _id;
    char* _name;
    char* _surname;
    int _age;
    int _pageCount;

public:

    Worker()
        : _id(0), _name(nullptr),
        _surname(nullptr), _age(0),
        _pageCount(0) {
    }

    Worker(int id,
        const char* name,
        const char* surname,
        int age,
        int pageCount)
        : _id(id), _age(age),
        _pageCount(pageCount) {

        assert(name != nullptr);
        assert(surname != nullptr);
        assert(age > 0);
        assert(pageCount > 0);

        _name = new char[strlen(name) + 1];
        strcpy(_name, name);

        _surname = new char[strlen(surname) + 1];
        strcpy(_surname, surname);
    }

    void print() const {

        cout << "Id: " << _id << endl;
        cout << "Name: " << _name << endl;
        cout << "Surname: " << _surname << endl;
        cout << "Age: " << _age << endl;
        cout << "Page Count: " << _pageCount << endl;
    }

    int getPageCount() const {
        return _pageCount;
    }

    const char* getName() const {
        return _name;
    }

    ~Worker() {

        delete[] _name;
        delete[] _surname;
    }
};



class WorkerQueue {
private:
    Worker** _workers;
    int _front;
    int _rear;
    int _count;
    int _capacity;

public:

    WorkerQueue(int capacity = 10)
        : _front(0), _rear(-1),
        _count(0), _capacity(capacity) {

        assert(capacity > 0);

        _workers = new Worker * [_capacity];
    }

    bool isEmpty() const {
        return _count == 0;
    }

    bool isFull() const {
        return _count == _capacity;
    }

    void enqueue(Worker* worker) {

        assert(worker != nullptr);

        if (isFull()) {
            cout << "Queue doludur!" << endl;
            return;
        }

        _rear = (_rear + 1) % _capacity;

        _workers[_rear] = worker;

        _count++;
    }

    Worker* dequeue() {

        if (isEmpty()) {
            return nullptr;
        }

        Worker* temp = _workers[_front];

        _front = (_front + 1) % _capacity;

        _count--;

        return temp;
    }

    Worker* front() const {

        if (isEmpty()) {
            return nullptr;
        }

        return _workers[_front];
    }

    ~WorkerQueue() {

        while (!isEmpty()) {

            Worker* worker = dequeue();

            delete worker;
        }

        delete[] _workers;
    }
};



class Printer {
private:
    WorkerQueue workerQueue;

public:

    Printer(int capacity = 10)
        : workerQueue(capacity) {
    }

    void addWorker(Worker* worker) {

        workerQueue.enqueue(worker);
    }

    void start() {

        cout << "Printer started..." << endl;
        cout << "======================" << endl;

        while (!workerQueue.isEmpty()) {

            Worker* worker = workerQueue.dequeue();

            cout << worker->getName()
                << " ishcisi ucun "
                << worker->getPageCount()
                << " sehife cap olunur..."
                << endl;

            cout << "Cap bitdi." << endl;
            cout << "----------------------" << endl;

            delete worker;
        }

        cout << "Novbe boshdur." << endl;
    }
};



int main() {

    Printer printer;

    printer.addWorker(
        new Worker(1, "Ali", "Memmedov", 25, 10));

    printer.addWorker(
        new Worker(2, "Veli", "Quliyev", 30, 7));

    printer.addWorker(
        new Worker(3, "Nicat", "Hasanov", 28, 15));

    printer.start();

    return 0;
}