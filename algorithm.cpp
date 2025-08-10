#include <iostream>
#include <iomanip>
using namespace std;

const int MAX = 10;

int main()
{
    int n, m, i, j, k;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[MAX][MAX], maxNeed[MAX][MAX], avail[MAX];
    int need[MAX][MAX], finish[MAX], safeSeq[MAX];
    int work[MAX];
    int availableHistory[MAX][MAX];
    int stepCount = 0;

    cout << "\nEnter Allocation Matrix:\n";
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Maximum Matrix:\n";
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            cin >> maxNeed[i][j];

    cout << "\nEnter Available Resources:\n";
    for (i = 0; i < m; i++)
        cin >> avail[i];

    // Need Matrix
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            need[i][j] = maxNeed[i][j] - alloc[i][j];

    // Initialize
    for (i = 0; i < n; i++)
        finish[i] = 0;
    for (i = 0; i < m; i++)
        work[i] = avail[i];

    // প্রথম Available store
    for (i = 0; i < m; i++)
        availableHistory[stepCount][i] = work[i];
    stepCount++;

    // Banker's Algorithm
    int count = 0;
    while (count < n)
    {
        bool found = false;
        for (i = 0; i < n; i++)
        {
            if (!finish[i])
            {
                for (j = 0; j < m; j++)
                    if (need[i][j] > work[j])
                        break;

                if (j == m)
                {
                    for (k = 0; k < m; k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = true;

                    for (k = 0; k < m; k++)
                        availableHistory[stepCount][k] = work[k];
                    stepCount++;
                }
            }
        }

        if (!found)
        {
            cout << "\nSystem is in **unsafe state** (Deadlock may occur).\n";
            return 1;
        }
    }

        // Available Matrix print
    cout << "\nAvailable Matrix after each step:\n";
    for (i = 0; i < stepCount; i++)
    {
        for (j = 0; j < m; j++)
            cout << setw(3) << availableHistory[i][j] << " ";
        cout << endl;
    }

    // Final Remaining (Need) Matrix print
    cout << "\nFinal Remaining (Need) Matrix:\n";
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            cout << setw(3) << need[i][j] << " ";
        cout << endl;
    }

    // আউটপুট
    cout << "\nSystem is in a **safe state**.\nSafe sequence: ";
    for (i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";
    cout << endl;

    return 0;
}
