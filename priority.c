#include <stdio.h>
int main()
{
    int n, i, time = 0;
    int at[20], bt[20], pr[20], rt[20];
    int ct[20], tat[20], wt[20];
    int completed = 0, highest, min;

    int gantt[1000], count = 0;
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nEnter AT, BT and Priority:\n");
    for(i = 0; i < n; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
        rt[i] = bt[i];
    }

    while(completed < n)
    {
        min = 9999;
        highest = -1;
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0 && pr[i] < min)
            {
                min = pr[i];
                highest = i;
            }
        }

        if(highest == -1)
        {
            gantt[count++] = -1;
            time++;
            continue;
        }

        if(count == 0 || gantt[count - 1] != highest)
        {
            gantt[count++] = highest;
        }

        rt[highest]--;
        time++;

        if(rt[highest] == 0)
        {
            completed++;

            ct[highest] = time;
            tat[highest] = ct[highest] - at[highest];
            wt[highest] = tat[highest] - bt[highest];
        }
    }

    // Gantt Chart
    printf("\nGANTT CHART:\n");

    printf("--------");
    for(i = 0; i < count; i++)
        printf("--------");
    printf("\n");

    printf("|");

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

        avg_tat += tat[i];
        avg_wt += wt[i];
    }
    printf("\nAverage TAT = %.2f", avg_tat / n);
    printf("\nAverage WT = %.2f\n", avg_wt / n);
    return 0;
}
