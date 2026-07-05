#include <iostream>

using namespace std;

int Max(int first, int second)
{
    return (first > second) ? first : second;
}

void KnapSack(int capacity, int weights[], int values[], int itemsCount)
{
    int** knapsackTable = new int*[itemsCount + 1];
    for (int i = 0; i <= itemsCount; i++)
    {
        knapsackTable[i] = new int[capacity + 1];
        for (int w = 0; w <= capacity; w++)
        {
            knapsackTable[i][w] = 0;
        }
    }

    for (int i = 0; i <= itemsCount; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            if (i == 0 || w == 0)
            {
                knapsackTable[i][w] = 0;
            }
            else if (weights[i - 1] <= w)
            {
                knapsackTable[i][w] = Max(values[i - 1] + knapsackTable[i - 1][w - weights[i - 1]], knapsackTable[i - 1][w]);
            }
            else
            {
                knapsackTable[i][w] = knapsackTable[i - 1][w];
            }
        }
    }

    int result = knapsackTable[itemsCount][capacity];
    cout << "Maximum Value in Knapsack = " << result << endl;

    int w = capacity;
    cout << "Selected Weights: ";
    for (int i = itemsCount; i > 0 && result > 0; i--)
    {
        if (result == knapsackTable[i - 1][w])
        {
            continue;
        }
        else
        {
            cout << weights[i - 1] << " ";
            result -= values[i - 1];
            w -= weights[i - 1];
        }
    }
    cout << endl;

    for (int i = 0; i <= itemsCount; i++)
    {
        delete[] knapsackTable[i];
    }
    delete[] knapsackTable;
}

int main()
{
    int values[] = {60, 100, 120};
    int weights[] = {10, 20, 30};
    int capacity = 50;
    int itemsCount = 3;

    cout << "Items (Value, Weight):" << endl;
    for (int i = 0; i < itemsCount; i++)
    {
        cout << "Item " << i + 1 << " - Value: " << values[i] << ", Weight: " << weights[i] << endl;
    }
    cout << "Knapsack Capacity: " << capacity << endl << endl;

    KnapSack(capacity, weights, values, itemsCount);

    return 0;
}
