
#include <stdio.h>

#define MAX 100

int main()
{
    int HT[MAX], m, n;
    int key, index, i, count;

    // Read hash table size
    printf("Enter the size of hash table: ");
    scanf("%d", &m);

    if (m <= 0 || m > MAX)
    {
        printf("Invalid table size");
        return 0;
    }

    // Initialize all locations as empty
    for (i = 0; i < m; i++)
    {
        HT[i] = -1;
    }

    // Read number of employee records
    printf("Enter number of employee records: ");
    scanf("%d", &n);

    // Insert employee keys
    for (i = 0; i < n; i++)
    {
        printf("Enter 4-digit employee key: ");
        scanf("%d", &key);

        // Hash function
        index = key % m;

        count = 0;

        // Linear probing to resolve collision
        while (HT[index] != -1 && count < m)
        {
            index = (index + 1) % m;
            count++;
        }

        if (count == m)
        {
            printf("Hash table is full. Cannot insert %d\n", key);
        }
        else
        {
            HT[index] = key;
            printf("Key %d inserted at address %02d\n", key, index);
        }
    }

    // Display hash table
    printf("\nHash Table:\n");

    for (i = 0; i < m; i++)
    {
        if (HT[i] == -1)
        {
            printf("%02d : EMPTY\n", i);
        }
        else
        {
            printf("%02d : %d\n", i, HT[i]);
        }
    }

    return 0;
}
