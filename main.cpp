#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <iomanip>
using namespace std;

struct StepInfo {
    int page;
    vector<int> frame;
    bool fault;
};

vector<StepInfo> fifoPageReplacement(vector<int> pages, int frameSize) {
    vector<int> frame(frameSize, -1);
    vector<StepInfo> steps;
    queue<int> loadOrder;

    for (int i = 0; i < (int)pages.size(); i++) {
        int p = pages[i];
        bool found = false;

        for (int j = 0; j < frameSize; j++) {
            if (frame[j] == p) { found = true; break; }
        }

        StepInfo s;
        s.page = p;

        if (found) {
            s.fault = false;
        } else {
            s.fault = true;
            int emptyIndex = -1;
            for (int j = 0; j < frameSize; j++) {
                if (frame[j] == -1) { emptyIndex = j; break; }
            }
            if (emptyIndex != -1) {
                frame[emptyIndex] = p;
                loadOrder.push(p);
            } else {
                int oldestPage = loadOrder.front();
                loadOrder.pop();
                for (int j = 0; j < frameSize; j++) {
                    if (frame[j] == oldestPage) { frame[j] = p; break; }
                }
                loadOrder.push(p);
            }
        }

        s.frame = frame;
        steps.push_back(s);
    }

    return steps;
}

void moveToTop(stack<int> &s, int p) {
    stack<int> temp;
    while (!s.empty() && s.top() != p) {
        temp.push(s.top());
        s.pop();
    }
    if (!s.empty()) s.pop();
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    s.push(p);
}

int removeBottom(stack<int> &s) {
    stack<int> temp;
    while (s.size() > 1) {
        temp.push(s.top());
        s.pop();
    }
    int bottomValue = s.top();
    s.pop();
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    return bottomValue;
}

vector<StepInfo> lruPageReplacement(vector<int> pages, int frameSize) {
    vector<int> frame(frameSize, -1);
    vector<StepInfo> steps;
    stack<int> lruStack;

    for (int i = 0; i < (int)pages.size(); i++) {
        int p = pages[i];
        bool found = false;

        for (int j = 0; j < frameSize; j++) {
            if (frame[j] == p) { found = true; break; }
        }

        StepInfo s;
        s.page = p;

        if (found) {
            s.fault = false;
            moveToTop(lruStack, p);
        } else {
            s.fault = true;
            int emptyIndex = -1;
            for (int j = 0; j < frameSize; j++) {
                if (frame[j] == -1) { emptyIndex = j; break; }
            }
            if (emptyIndex != -1) {
                frame[emptyIndex] = p;
            } else {
                int lruPage = removeBottom(lruStack);
                for (int j = 0; j < frameSize; j++) {
                    if (frame[j] == lruPage) { frame[j] = p; break; }
                }
            }
            lruStack.push(p);
        }

        s.frame = frame;
        steps.push_back(s);
    }

    return steps;
}

vector<StepInfo> optimalPageReplacement(vector<int> pages, int frameSize) {
    vector<int> frame(frameSize, -1);
    vector<StepInfo> steps;

    for (int i = 0; i < (int)pages.size(); i++) {
        int p = pages[i];
        bool found = false;

        for (int j = 0; j < frameSize; j++) {
            if (frame[j] == p) { found = true; break; }
        }

        StepInfo s;
        s.page = p;

        if (found) {
            s.fault = false;
        } else {
            s.fault = true;
            int emptyIndex = -1;
            for (int j = 0; j < frameSize; j++) {
                if (frame[j] == -1) { emptyIndex = j; break; }
            }
            if (emptyIndex != -1) {
                frame[emptyIndex] = p;
            } else {
                int farIndex = 0;
                int farValue = -1;
                for (int j = 0; j < frameSize; j++) {
                    int nextUse = 9999;
                    for (int k = i + 1; k < (int)pages.size(); k++) {
                        if (pages[k] == frame[j]) { nextUse = k; break; }
                    }
                    if (nextUse > farValue) { farValue = nextUse; farIndex = j; }
                }
                frame[farIndex] = p;
            }
        }

        s.frame = frame;
        steps.push_back(s);
    }

    return steps;
}

int countFaults(vector<StepInfo> steps) {
    int count = 0;
    for (int i = 0; i < (int)steps.size(); i++) {
        if (steps[i].fault) count++;
    }
    return count;
}

void printStepsTable(string algoName, vector<StepInfo> steps, int frameSize) {
    cout << "\n---- " << algoName << " ----" << endl;
    cout << setw(6) << "Page";
    for (int j = 0; j < frameSize; j++) cout << setw(8) << ("F" + to_string(j));
    cout << setw(10) << "Result" << endl;

    for (int i = 0; i < (int)steps.size(); i++) {
        cout << setw(6) << steps[i].page;
        for (int j = 0; j < frameSize; j++) {
            if (steps[i].frame[j] == -1) cout << setw(8) << "-";
            else cout << setw(8) << steps[i].frame[j];
        }
        cout << setw(10) << (steps[i].fault ? "Fault" : "Hit") << endl;
    }
    cout << "Total Page Faults: " << countFaults(steps) << endl;
}

vector<vector<int>> calculateNeed(vector<vector<int>> maxDemand, vector<vector<int>> allocation, int n, int m) {
    vector<vector<int>> need(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = maxDemand[i][j] - allocation[i][j];
    return need;
}

bool checkSafety(vector<vector<int>> need, vector<vector<int>> allocation, vector<int> available,
                  int n, int m, vector<int> &safeSeq) {
    vector<int> work = available;
    queue<int> pending;
    for (int i = 0; i < n; i++) pending.push(i);

    while (!pending.empty()) {
        int passSize = (int)pending.size();
        bool progressThisPass = false;

        for (int count = 0; count < passSize; count++) {
            int p = pending.front();
            pending.pop();

            bool canRun = true;
            for (int j = 0; j < m; j++) {
                if (need[p][j] > work[j]) { canRun = false; break; }
            }

            if (canRun) {
                for (int j = 0; j < m; j++) work[j] = work[j] + allocation[p][j];
                safeSeq.push_back(p);
                progressThisPass = true;
            } else {
                pending.push(p);
            }
        }

        if (!progressThisPass) break;
    }

    return pending.empty();
}

void printMatrix(string title, vector<vector<int>> matrix) {
    cout << "\n" << title << ":" << endl;
    for (int i = 0; i < (int)matrix.size(); i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < (int)matrix[i].size(); j++) cout << setw(4) << matrix[i][j];
        cout << endl;
    }
}

int main() {
    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "      OPERATING SYSTEM SIMULATOR\n";
        cout << "=====================================\n";
        cout << "1. Page Replacement Algorithms\n";
        cout << "2. Deadlock Avoidance (Banker's Algorithm)\n";
        cout << "3. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            cout << "\n===== PAGE REPLACEMENT MODULE =====\n";

            int pageCount;
            cout << "Enter number of pages in reference string: ";
            cin >> pageCount;

            vector<int> pages(pageCount);

            cout << "Enter reference string: ";
            for (int i = 0; i < pageCount; i++)
                cin >> pages[i];

            int frameSize;
            cout << "Enter number of frames: ";
            cin >> frameSize;

            vector<StepInfo> fifoSteps =
                fifoPageReplacement(pages, frameSize);

            vector<StepInfo> lruSteps =
                lruPageReplacement(pages, frameSize);

            vector<StepInfo> optimalSteps =
                optimalPageReplacement(pages, frameSize);

            printStepsTable("FIFO", fifoSteps, frameSize);
            printStepsTable("LRU", lruSteps, frameSize);
            printStepsTable("Optimal", optimalSteps, frameSize);

            break;
        }

        case 2: {
            cout << "\n===== DEADLOCK AVOIDANCE MODULE =====\n";

            int n, m;

            cout << "Enter number of processes: ";
            cin >> n;

            cout << "Enter number of resource types: ";
            cin >> m;

            vector<vector<int>> allocation(n, vector<int>(m));
            vector<vector<int>> maxDemand(n, vector<int>(m));

            cout << "\nEnter Allocation Matrix:\n";
            for (int i = 0; i < n; i++) {
                cout << "P" << i << ": ";
                for (int j = 0; j < m; j++)
                    cin >> allocation[i][j];
            }

            cout << "\nEnter Max Matrix:\n";
            for (int i = 0; i < n; i++) {
                cout << "P" << i << ": ";
                for (int j = 0; j < m; j++)
                    cin >> maxDemand[i][j];
            }

            vector<int> available(m);

            cout << "\nEnter Available Resources: ";
            for (int j = 0; j < m; j++)
                cin >> available[j];

            vector<vector<int>> need =
                calculateNeed(maxDemand, allocation, n, m);

            printMatrix("Allocation", allocation);
            printMatrix("Max", maxDemand);
            printMatrix("Need", need);

            vector<int> safeSeq;

            bool isSafe =
                checkSafety(need, allocation, available,
                            n, m, safeSeq);

            if (isSafe) {
                cout << "\nSystem is in SAFE state.\n";
                cout << "Safe Sequence: ";

                for (int i = 0; i < safeSeq.size(); i++) {
                    cout << "P" << safeSeq[i];

                    if (i != safeSeq.size() - 1)
                        cout << " -> ";
                }

                cout << endl;
            }
            else {
                cout << "\nSystem is in UNSAFE state.\n";
            }

            break;
        }

        case 3:
            cout << "\nThank you for using the simulator.\n";
            break;

        default:
            cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 3);

    return 0;
}
