#include <iostream>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <windows.h>

using namespace std;

/* ===================== GLOBAL LOCK ===================== */
CRITICAL_SECTION plmLock;

/* ===================== ENUM ===================== */
enum LifecycleState {
    CREATED, IN_DESIGN, IN_REVIEW, RELEASED, OBSOLETE
};

string toString(int s) {
    switch (s) {
        case CREATED: return "CREATED";
        case IN_DESIGN: return "IN_DESIGN";
        case IN_REVIEW: return "IN_REVIEW";
        case RELEASED: return "RELEASED";
        case OBSOLETE: return "OBSOLETE";
    }
    return "UNKNOWN";
}

/* ===================== PRODUCT ===================== */
struct Product {
    int id;
    string name;
    int majorV, minorV;
    int state;

    Product() {}
    Product(int i, const string& n)
        : id(i), name(n), majorV(1), minorV(0), state(CREATED) {}

    void promote() {
        if (state < RELEASED) state++;
    }

    void bumpVersion() {
        minorV++;
    }
};

/* ===================== CHANGE REQUEST ===================== */
struct ChangeRequest {
    int id;
    int productId;
    bool approved;
};

/* ===================== PLM SYSTEM ===================== */
class PLMSystem {
private:
    unordered_map<int, Product> products;
    unordered_map<int, ChangeRequest> ecrs;
    int productCounter = 1000;
    int ecrCounter = 1;

public:
    int createProduct(const string& name) {
        EnterCriticalSection(&plmLock);
        products[productCounter] = Product(productCounter, name);
        LeaveCriticalSection(&plmLock);
        return productCounter++;
    }

    void promoteProduct(int pid) {
        EnterCriticalSection(&plmLock);
        products[pid].promote();
        LeaveCriticalSection(&plmLock);
    }

    int raiseECR(int pid) {
        EnterCriticalSection(&plmLock);
        ChangeRequest cr;
        cr.id = ecrCounter;
        cr.productId = pid;
        cr.approved = false;
        ecrs[ecrCounter] = cr;
        LeaveCriticalSection(&plmLock);
        return ecrCounter++;
    }

    void approveECR(int ecrId) {
        EnterCriticalSection(&plmLock);
        if (!ecrs[ecrId].approved) {
            ecrs[ecrId].approved = true;
            products[ecrs[ecrId].productId].bumpVersion();
        }
        LeaveCriticalSection(&plmLock);
    }

    static DWORD WINAPI approveThread(LPVOID arg) {
        int ecrId = *(int*)arg;
        getInstance()->approveECR(ecrId);
        return 0;
    }

    void processECRsParallel() {
        vector<HANDLE> threads;
        vector<int> ecrIds;

        for (auto &e : ecrs)
            ecrIds.push_back(e.first);

        for (int id : ecrIds) {
            HANDLE hThread = CreateThread(
                NULL, 0, approveThread, &id, 0, NULL
            );
            threads.push_back(hThread);
        }

        WaitForMultipleObjects(
            threads.size(), threads.data(), TRUE, INFINITE
        );

        for (HANDLE h : threads)
            CloseHandle(h);
    }

    void save(const string& file) {
        EnterCriticalSection(&plmLock);
        ofstream out(file);
        for (auto &p : products) {
            out << p.second.id << " "
                << p.second.name << " "
                << p.second.majorV << " "
                << p.second.minorV << " "
                << p.second.state << "\n";
        }
        LeaveCriticalSection(&plmLock);
    }

    void load(const string& file) {
        EnterCriticalSection(&plmLock);
        ifstream in(file);
        if (!in) {
            LeaveCriticalSection(&plmLock);
            return;
        }

        Product p;
        while (in >> p.id >> p.name >> p.majorV >> p.minorV >> p.state) {
            products[p.id] = p;
            productCounter = max(productCounter, p.id + 1);
        }
        LeaveCriticalSection(&plmLock);
    }

    void display() {
        cout << "\n--- PLM SYSTEM STATE ---\n";
        for (auto &p : products) {
            cout << p.second.id << " | "
                 << p.second.name << " | v"
                 << p.second.majorV << "."
                 << p.second.minorV << " | "
                 << toString(p.second.state) << endl;
        }
    }

    static PLMSystem* getInstance() {
        static PLMSystem instance;
        return &instance;
    }
};

/* ===================== MAIN ===================== */
int main() {
    InitializeCriticalSection(&plmLock);

    PLMSystem* plm = PLMSystem::getInstance();

    plm->load("plm_data.txt");

    int engine = plm->createProduct("Engine");
    int gearbox = plm->createProduct("Gearbox");

    plm->promoteProduct(engine);
    plm->promoteProduct(engine);

    plm->raiseECR(engine);
    plm->raiseECR(gearbox);

    plm->processECRsParallel();

    plm->display();
    plm->save("plm_data.txt");

    DeleteCriticalSection(&plmLock);
    return 0;
}
