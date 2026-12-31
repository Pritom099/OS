#include <stdio.h>
int main()
{
    int n, i, time = 0;
    int bt[20], at[20], rt[20];
    int ct[20], wt[20], tat[20];
    int completed = 0, shortest, min;
    int gantt[1000], count = 0;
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
            if(count == 0 || gantt[count - 1] != -1)
                gantt[count++] = -1;

            time++;
            continue;
        }

        if(count == 0 || gantt[count - 1] != shortest)
            gantt[count++] = shortest;

        rt[shortest]--;
        time++;
        if(rt[shortest] == 0)
        {
            completed++;

            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }
    printf("\nGANTT CHART:\n");
    printf("--------");
    for(i = 0; i < count; i++)
        printf("--------");

    printf("\n|");

    time = 0;

    for(i = 0; i < count; i++)
    {
        if(gantt[i] == -1)
            printf(" IDLE |");
        else
            printf("  P%d  |", gantt[i] + 1);
    }

    printf("\n--------");
    for(i = 0; i < count; i++)
        printf("--------");

    printf("\n0");

    // Display time intervals
    time = 0;

    for(i = 0; i < count; i++)
    {
        if(gantt[i] == -1)
            time++;
        else
            time++;

        printf("       %d", time);
    }
    printf("\n\nProcess\tTAT\tWT\n");
    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\n", i + 1, tat[i], wt[i]);

        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    printf("\nAverage WT = %.2f", avg_wt / n);
    printf("\nAverage TAT = %.2f\n", avg_tat / n);
    return 0;
}
