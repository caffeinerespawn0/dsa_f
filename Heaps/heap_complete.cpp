#include<iostream>
using namespace std;
class Heap {
    int *arr;
    int size;
    int total_size;
    bool maxHeap;   

    // Determines priority according to heap type
    bool hasPriority(int a, int b) {
        if(maxHeap)
            return a > b;
        return a < b;
    }

    // Move element upwards
    void HeapifyUp(int index) {
        while(index > 0) {
            int parent = (index-1)/2;

            if(hasPriority(arr[index], arr[parent])) {
                swap(arr[index], arr[parent]);
                index = parent;
            }
            else
                break;
        }
    }

    // Move element downwards
    void HeapifyDown(int index) {
        int best = index;
        int left = 2*index+1;
        int right = 2*index+2;

        if(left < size && hasPriority(arr[left], arr[best]))
            best = left;

        if(right < size && hasPriority(arr[right], arr[best]))
            best = right;

        if(best != index) {
            swap(arr[index], arr[best]);
            HeapifyDown(best);
        }
    }

public:

    Heap(int capacity, bool isMax) {
        arr = new int[capacity];
        size = 0;
        total_size = capacity;
        maxHeap = isMax;
    }

    // INSERT
    void insert(int value) {
        if(size == total_size) {
            cout << "Heap Overflow\n";
            return;
        }

        arr[size] = value;
        size++;

        HeapifyUp(size-1);
    }

    // PEEK
    int peek() {
        if(size == 0) {
            cout << "Heap is empty\n";
            return -1;
        }

        return arr[0];
    }

    // DELETE ROOT / EXTRACT MIN OR MAX
    int extractRoot() {
        if(size == 0) {
            cout << "Heap Underflow\n";
            return -1;
        }

        int root = arr[0];

        arr[0] = arr[size-1];
        size--;

        if(size > 0)
            HeapifyDown(0);

        return root;
    }

    // BUILD HEAP USING STEP-DOWN METHOD
    void BuildHeap(int input[], int n) {
        if(n > total_size) {
            cout << "Insufficient capacity\n";
            return;
        }

        size = n;

        for(int i=0; i<n; i++)
            arr[i] = input[i];

        for(int i=size/2-1; i>=0; i--) {
            HeapifyDown(i);
        }
    }

    // SEARCH
    int search(int value) {
        for(int i=0; i<size; i++) {
            if(arr[i] == value)
                return i;
        }

        return -1;
    }

    // DELETE ELEMENT AT ANY INDEX
    void deleteAt(int index) {
        if(index < 0 || index >= size) {
            cout << "Invalid index\n";
            return;
        }

        arr[index] = arr[size-1];
        size--;

        if(index < size) {
            int parent = (index-1)/2;

            if(index > 0 &&
               hasPriority(arr[index], arr[parent])) {
                HeapifyUp(index);
            }
            else {
                HeapifyDown(index);
            }
        }
    }

    // UPDATE AN ELEMENT
    void updateKey(int index, int newValue) {
        if(index < 0 || index >= size) {
            cout << "Invalid index\n";
            return;
        }

        arr[index] = newValue;

        if(index > 0 &&
           hasPriority(arr[index], arr[(index-1)/2])) {
            HeapifyUp(index);
        }
        else {
            HeapifyDown(index);
        }
    }

    // PRINT
    void print() {
        for(int i=0; i<size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }

    // SIZE
    int getSize() {
        return size;
    }

    // EMPTY
    bool empty() {
        return size == 0;
    }

    ~Heap() {
        delete[] arr;
    }
};

int main() {

    // TRUE = MAX HEAP
    // FALSE = MIN HEAP

    Heap H1(20, true);
    Heap H2(20, false);

    int arr[] = {10,3,8,9,5,13,18,14,11,70};

    H1.BuildHeap(arr,10);
    H2.BuildHeap(arr,10);

    cout << "Max Heap: ";
    H1.print();

    cout << "Min Heap: ";
    H2.print();

    cout << "\nMaximum: " << H1.peek();
    cout << "\nMinimum: " << H2.peek();

    cout << "\n\nExtracted from Max Heap: "
         << H1.extractRoot();

    cout << "\nExtracted from Min Heap: "
         << H2.extractRoot();

    cout << "\n\nMax Heap after extraction: ";
    H1.print();

    cout << "Min Heap after extraction: ";
    H2.print();

    H1.insert(100);
    H2.insert(1);

    cout << "\nAfter insertion:\n";

    H1.print();
    H2.print();

    return 0;
}
