#include <iostream>

using namespace std;

class MaxHeap
{
    int* heapArray;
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
        int* newArray = new int[capacity];
        for (int i = 0; i < size; i++)
        {
            newArray[i] = heapArray[i];
        }
        delete[] heapArray;
        heapArray = newArray;
    }

    void HeapifyUp(int index)
    {
        while (index > 0 && heapArray[Parent(index)] < heapArray[index])
        {
            Swap(heapArray[Parent(index)], heapArray[index]);
            index = Parent(index);
        }
    }

    void HeapifyDown(int index)
    {
        int maxIndex = index;
        int left = LeftChild(index);
        int right = RightChild(index);

        if (left < size && heapArray[left] > heapArray[maxIndex])
        {
            maxIndex = left;
        }
        if (right < size && heapArray[right] > heapArray[maxIndex])
        {
            maxIndex = right;
        }

        if (index != maxIndex)
        {
            Swap(heapArray[index], heapArray[maxIndex]);
            HeapifyDown(maxIndex);
        }
    }

public:
    MaxHeap(int initialCapacity = 10)
    {
        capacity = initialCapacity;
        size = 0;
        heapArray = new int[capacity];
    }

    ~MaxHeap()
    {
        delete[] heapArray;
    }

    void Insert(int value)
    {
        if (size == capacity)
        {
            Resize();
        }
        heapArray[size] = value;
        size++;
        HeapifyUp(size - 1);
        cout << "Inserted " << value << " into Max-Heap." << endl;
    }

    int ExtractMax()
    {
        if (size <= 0)
        {
            cout << "Heap Underflow! Cannot extract." << endl;
            return -1;
        }
        if (size == 1)
        {
            size--;
            return heapArray[0];
        }

        int rootValue = heapArray[0];
        heapArray[0] = heapArray[size - 1];
        size--;
        HeapifyDown(0);

        return rootValue;
    }

    int GetMax()
    {
        if (size <= 0)
        {
            cout << "Heap is empty!" << endl;
            return -1;
        }
        return heapArray[0];
    }

    void Display()
    {
        cout << "Max-Heap structure: ";
        for (int i = 0; i < size; i++)
        {
            cout << heapArray[i] << " ";
        }
        cout << endl;
    }
};

int main()
{
    MaxHeap heap;
    int choice, val;
    do
    {
        cout << "\n1. Insert\n2. Extract Max\n3. Get Max\n4. Display\n5. Exit\nEnter Your Choice: ";
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            cout << "Enter Value to Insert: ";
            cin >> val;
            heap.Insert(val);
            break;
        case 2:
            val = heap.ExtractMax();
            if (val != -1)
            {
                cout << "Extracted Max: " << val << endl;
            }
            break;
        case 3:
            val = heap.GetMax();
            if (val != -1)
            {
                cout << "Current Max: " << val << endl;
            }
            break;
        case 4:
            heap.Display();
            break;
        default:
            cout << "Invalid Choice!" << endl;
        }
        system("pause");
        system("cls");
    } while (true);
    return 0;
}
