
#include <stdio.h>
#include <string.h>

int main()
{
    char data[100], gen[50], temp[150], received[150];
    int i, j, n, g, error = 0;

    printf("Enter data: ");
    scanf("%s", data);

    printf("Enter generator: ");
    scanf("%s", gen);

    n = strlen(data);
    g = strlen(gen);

    // Append zeros
    strcpy(temp, data);

    for (i = 0; i < g - 1; i++)
        temp[n + i] = '0';

    temp[n + g - 1] = '\0';

    // CRC division
    for (i = 0; i < n; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < g; j++)
            {
                if (temp[i + j] == gen[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    // Append checksum to original data
    for (i = 0; i < g - 1; i++)
        data[n + i] = temp[n + i];

    data[n + g - 1] = '\0';

    printf("\nChecksum: ");
    printf("%s", temp + n);

    printf("\nTransmitted data: %s\n", data);

    // Receive data
    printf("\nEnter received data: ");
    scanf("%s", received);

    strcpy(temp, received);
    n = strlen(received);

    // Check received data
    for (i = 0; i <= n - g; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < g; j++)
            {
                if (temp[i + j] == gen[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    // Check remainder
    for (i = n - g + 1; i < n; i++)
    {
        if (temp[i] != '0')
        {
            error = 1;
            break;
        }
    }

    if (error == 0)
        printf("No error detected\n");
    else
        printf("Error detected\n");

    return 0;
}
