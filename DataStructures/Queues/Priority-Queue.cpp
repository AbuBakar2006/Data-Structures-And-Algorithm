#include <iostream>

using namespace std;

class PriorityQueue
{
    int* heap;
    int capacity;
    int size;

    int Parent(int index) { return (index - 1) / 2; }
    int LeftChild(int index) { return 2 * index + 1; }
    int RightChild(int index) { return 2 * index + 2; }

    void Swap(int& a, int& b)
    {
        int temp = a;
        a = b;
        b = temp;
    }

    void Resize()
    {
        capacity *= 2;
        int* newHeap = new int[capacity];
        for (int i = 0; i < size; i++)
        {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
    }

    void HeapifyUp(int index)
    {
        while (index > 0 && heap[Parent(index)] < heap[index])
        {
            Swap(heap[Parent(index)], heap[index]);
            index = Parent(index);
        }
    }

    void HeapifyDown(int index)
    {
        int maxIndex = index;
        int left = LeftChild(index);
        int right = RightChild(index);

        if (left < size && heap[left] > heap[maxIndex])
        {
            maxIndex = left;
        }
        if (right < size && heap[right] > heap[maxIndex])
        {
            maxIndex = right;
        }

        if (index != maxIndex)
        {
            Swap(heap[index], heap[maxIndex]);
            HeapifyDown(maxIndex);
        }
    }

public:
    PriorityQueue(int initialCapacity = 10)
    {
        capacity = initialCapacity;
        size = 0;
        heap = new int[capacity];
    }

    ~PriorityQueue()
    {
        delete[] heap;
    }

    void Insert(int value)
    {
        if (size == capacity)
        {
            Resize();
        }
        heap[size] = value;
        size++;
        HeapifyUp(size - 1);
        cout << "Inserted " << value << " in Priority Queue." << endl;
    }

    int ExtractMax()
    {
        if (IsEmpty())
        {
            cout << "Priority Queue is Empty! Cannot extract." << endl;
            return -1;
        }
        int maxValue = heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (!IsEmpty())
        {
            HeapifyDown(0);
        }
        return maxValue;
    }

    int PeekMax()
    {
        if (IsEmpty())
        {
            cout << "Priority Queue is Empty!" << endl;
            return -1;
        }
        return heap[0];
    }

    bool IsEmpty()
    {
        return size == 0;
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << "Priority Queue is Empty." << endl;
            return;
        }
        cout << "Max-Heap Elements (Priority Queue): ";
        for (int i = 0; i < size; i++)
        {
            cout << heap[i] << " ";
        }
        cout << endl;
    }
};

int main()
{
    PriorityQueue pq;
    int choice, val;
    do
    {
        cout << "\n1. Insert\n2. Extract Max\n3. Peek Max\n4. Display\n5. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Insert: ";
            cin >> val;
            pq.Insert(val);
            break;
        case 2:
            val = pq.ExtractMax();
            if (val != -1)
            {
                cout << "Extracted Max: " << val << endl;
            }
            break;
        case 3:
            val = pq.PeekMax();
            if (val != -1)
            {
                cout << "Max element is: " << val << endl;
            }
            break;
        case 4:
            pq.Display();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
