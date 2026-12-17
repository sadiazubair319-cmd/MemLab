
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <unordered_map>
using namespace std;


void memoryAllocation() {
    int n, m;
    cout << "\nNumber of memory blocks: ";
    cin >> n;

    vector<int> blocks(n);
    cout << "Enter block sizes:\n";
    for (int i = 0; i < n; i++) cin >> blocks[i];

    cout << "Number of processes: ";
    cin >> m;

    vector<int> processes(m);
    cout << "Enter process sizes:\n";
    for (int i = 0; i < m; i++) cin >> processes[i];

    cout << "\n1. First Fit\n2. Best Fit\n3. Worst Fit\n4. Next Fit\n";
    cout << "Choose algorithm: ";
    int choice;
    cin >> choice;

    vector<int> remaining = blocks;
    vector<int> allocation(m, -1);
    int last = 0;

    for (int i = 0; i < m; i++) {
        int selected = -1;

        if (choice == 1) {
            for (int j = 0; j < n; j++)
                if (remaining[j] >= processes[i]) {
                    selected = j;
                    break;
                }
        }
        else if (choice == 2) {
            for (int j = 0; j < n; j++)
                if (remaining[j] >= processes[i] &&
                    (selected == -1 || remaining[j] < remaining[selected]))
                    selected = j;
        }
        else if (choice == 3) {
            for (int j = 0; j < n; j++)
                if (remaining[j] >= processes[i] &&
                    (selected == -1 || remaining[j] > remaining[selected]))
                    selected = j;
        }
        else if (choice == 4) {
            for (int k = 0; k < n; k++) {
                int j = (last + k) % n;
                if (remaining[j] >= processes[i]) {
                    selected = j;
                    break;
                }
            }
        }

        if (selected != -1) {
            allocation[i] = selected;
            remaining[selected] -= processes[i];
            if (choice == 4) last = (selected + 1) % n;
        }
    }

    cout << "\nProcess\tSize\tBlock\n";
    for (int i = 0; i < m; i++) {
        cout << i + 1 << "\t" << processes[i] << "\t";
        if (allocation[i] == -1) cout << "Not Allocated\n";
        else cout << allocation[i] + 1 << "\n";
    }
}


void paging() {
    int pageSize, frameCount, pageCount;
    cout << "\nEnter page size: ";
    cin >> pageSize;
    cout << "Enter number of frames: ";
    cin >> frameCount;
    cout << "Enter number of pages: ";
    cin >> pageCount;

    vector<int> pageTable(pageCount);
    cout << "Enter frame number for each page (-1 if not present):\n";
    for (int i = 0; i < pageCount; i++) cin >> pageTable[i];

    unordered_map<int, int> tlb;
    int address;
    cout << "Enter logical address: ";
    cin >> address;

    if (address < 0) {
        cout << "Invalid logical address.\n";
        return;
    }

    int page = address / pageSize;
    int offset = address % pageSize;

    if (page >= pageCount) {
        cout << "Invalid page number.\n";
        return;
    }

    cout << "Page Number: " << page << "\n";
    cout << "Offset: " << offset << "\n";

    int frame;
    if (tlb.find(page) != tlb.end()) {
        cout << "TLB HIT\n";
        frame = tlb[page];
    } else {
        cout << "TLB MISS\n";
        frame = pageTable[page];
        if (frame == -1) {
            cout << "Page fault: Page is not in memory.\n";
            return;
        }
        tlb[page] = frame;
    }

    cout << "Frame Number: " << frame << "\n";
    cout << "Physical Address: " << frame * pageSize + offset << "\n";
}

// ---------- PAGE REPLACEMENT ----------
void pageReplacement() {
    int n, frames, choice;
    cout << "\nNumber of page references: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter page reference string:\n";
    for (int i = 0; i < n; i++) cin >> pages[i];

    cout << "Number of frames: ";
    cin >> frames;

    if (frames <= 0 || n <= 0) {
        cout << "Invalid input.\n";
        return;
    }

    cout << "\n1. FIFO\n2. LRU\n3. Optimal\n4. Clock\n";
    cout << "Choose algorithm: ";
    cin >> choice;

    vector<int> memory;
    int faults = 0, hits = 0, pointer = 0;
    vector<bool> useBit(frames, false);

    for (int i = 0; i < n; i++) {
        int p = pages[i];
        auto it = find(memory.begin(), memory.end(), p);

        if (it != memory.end()) {
            hits++;
            if (choice == 4) {
                int pos = it - memory.begin();
                useBit[pos] = true;
            }
        } else {
            faults++;

            if ((int)memory.size() < frames) {
                memory.push_back(p);
                if (choice == 4) useBit[memory.size() - 1] = true;
            }
            else if (choice == 1) {
                memory.erase(memory.begin());
                memory.push_back(p);
            }
            else if (choice == 2) {
                int victim = 0, oldest = INT_MAX;
                for (int j = 0; j < (int)memory.size(); j++) {
                    int lastUsed = -1;
                    for (int k = i - 1; k >= 0; k--)
                        if (pages[k] == memory[j]) {
                            lastUsed = k;
                            break;
                        }
                    if (lastUsed < oldest) {
                        oldest = lastUsed;
                        victim = j;
                    }
                }
                memory[victim] = p;
            }
            else if (choice == 3) {
                int victim = 0, farthest = -1;
                for (int j = 0; j < (int)memory.size(); j++) {
                    int nextUse = INT_MAX;
                    for (int k = i + 1; k < n; k++)
                        if (pages[k] == memory[j]) {
                            nextUse = k;
                            break;
                        }
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        victim = j;
                    }
                }
                memory[victim] = p;
            }
            else if (choice == 4) {
                while (useBit[pointer]) {
                    useBit[pointer] = false;
                    pointer = (pointer + 1) % frames;
                }
                memory[pointer] = p;
                useBit[pointer] = true;
                pointer = (pointer + 1) % frames;
            }
            else {
                cout << "Invalid algorithm choice.\n";
                return;
            }
        }

        cout << "After page " << p << ": ";
        for (int x : memory) cout << x << " ";
        cout << "\n";
    }

    cout << "\nPage Faults: " << faults << "\n";
    cout << "Page Hits: " << hits << "\n";
}


int main() {
    int choice;

    do {
        cout << "\n========== MEMLAB ==========\n";
        cout << "1. Memory Allocation\n";
        cout << "2. Paging and Address Translation\n";
        cout << "3. Page Replacement\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: memoryAllocation(); break;
            case 2: paging(); break;
            case 3: pageReplacement(); break;
            case 0: cout << "Exiting MemLab. Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
