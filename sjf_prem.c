#include <stdio.h>
int main()
{
    int n, i, time = 0;
    int bt[20], at[20], rt[20];
    int ct[20], wt[20], tat[20];
    int completed = 0, shortest;
    int min;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nEnter Burst Time and Arrival Time:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d %d", &bt[i], &at[i]);

        rt[i] = bt[i];
    }

    while(completed < n)
    {
        min = 9999;
        shortest = -1;

        // Find process with shortest remaining time
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0 && rt[i] < min)
            {
                min = rt[i];
                shortest = i;
            }
        }

        if(shortest == -1)
        {
            time++;
            continue;
        }

        // Execute process for 1 unit
        rt[shortest]--;
        time++;

        // Check whether process is completed
        if(rt[shortest] == 0)
        {
            completed++;

            ct[shortest] = time;

            tat[shortest] = ct[shortest] - at[shortest];

            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    printf("\nProcess\tBT\tAT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, bt[i], at[i], ct[i],
        tat[i], wt[i]);

        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat / n);

    return 0;
}
