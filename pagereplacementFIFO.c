#include <stdio.h>

int main()
{
    int frames[10], pages[50];
    int n, f;
    int i, j;
    int k = 0;
    int faults = 0, hits = 0;
    int found;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    printf("Enter the reference string:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    /* Initialize frames */
    for(i = 0; i < f; i++)
    {
        frames[i] = -1;
    }

    printf("\nExecution:\n");

    for(i = 0; i < n; i++)
    {
        found = 0;

        /* Check for page hit */
        for(j = 0; j < f; j++)
        {
            if(frames[j] == pages[i])
            {
                found = 1;
                hits++;
                printf("%d => Hit\t", pages[i]);
                break;
            }
        }

        /* Page fault occurs */
        if(found == 0)
        {
            frames[k] = pages[i];
            k = (k + 1) % f;

            faults++;
            printf("%d => Miss\t", pages[i]);
        }

        /* Display frames */
        for(j = 0; j < f; j++)
        {
            printf("%d ", frames[j]);
        }

        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", faults);
    printf("Total Page Hits = %d\n", hits);

    return 0;
}