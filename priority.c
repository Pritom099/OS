#include <stdio.h>
int main()
{
    int n, i, time = 0;
    int at[20], bt[20], pr[20], rt[20];
    int ct[20], tat[20], wt[20];
    int completed = 0, highest;
    int min;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("\nEnter Arrival Time, Burst Time and Priority:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d: ", i + 1);

        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);

        rt[i] = bt[i];
    }

    // Preemptive Priority Scheduling
    while(completed < n)
    {
        min = 9999;
        highest = -1;

        // Find highest priority process
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0 && pr[i] < min)
            {
                min = pr[i];
                highest = i;
            }
        }

        // If no process has arrived
        if(highest == -1)
        {
            time++;
            continue;
        }

        // Execute process for one unit
        rt[highest]--;
        time++;

        // Check process completion
        if(rt[highest] == 0)
        {
            completed++;

            ct[highest] = time;

            tat[highest] = ct[highest] - at[highest];

            wt[highest] = tat[highest] - bt[highest];
        }
    }
    // Display result
    printf("\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], pr[i],
        ct[i], tat[i], wt[i]);

        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat / n);
    return 0;
}
