#include <stdio.h>
#include <stdlib.h>

void zad1() {
    int N, M, check = 1, temp = 0;

    printf("Задайте размера на двумерния масив: ");
    scanf("%d %d", &N, &M);

    int** numbers = (int**)malloc(N * sizeof(int*));

    if(numbers == NULL) {
        printf("Неуспешно задаване на памет!");
        return;
    }

    for(int i = 0; i < N; i++) {
        numbers[i] = (int*)malloc(M * sizeof(int));
        if (numbers[i] == NULL) {
            printf("Неуспешно задаване на памет!");
            for (int k = 0; k < i; k++) {
                free(numbers[k]);
            }
            free(numbers);
            return;
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            printf("Въведете [%d][%d]: ", i, j);
            scanf("%d", &numbers[i][j]);
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M - 1; j++) {
            if(numbers[i][j] > numbers[i][j + 1]) {
                check = 0;
                break;
            }
        }
    }

    for (int j = 0; j < M; j++) { 
        for (int i = 0; i < N - 1; i++) { 
            if (numbers[i][j] < numbers[i + 1][j]) { 
                check = 0;
                break;
            }
        }
        if (check == 0) break;
    }

    printf("Масивът е:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", numbers[i][j]);
        }
        printf("\n");
    }

    if(check == 1) {
        printf("Условието е изпълнено.\n");
    }
    else {
        printf("Условието НЕ е изпълнено.\n");
    }

    for(int i = 0; i < N; i++) {
        free(numbers[i]);
    }

    free(numbers);
}

void zad2() {
     int N, M;

    printf("Задайте размера на двумерния масив: ");
    scanf("%d %d", &N, &M);

    int** numbers = (int**)malloc(N * sizeof(int*));

    if(numbers == NULL) {
        printf("Неуспешно задаване на памет!");
        return;
    }

    for(int i = 0; i < N; i++) {
        numbers[i] = (int*)malloc(M * sizeof(int));
        if(numbers[i] == NULL) {
            for(int k = 0; k < i; k++) {
            free(numbers[k]);
            }

            free(numbers);

            return;
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            printf("Въведете [%d][%d]: ", i, j);
            scanf("%d", &numbers[i][j]);
        }
    }

    int maxSum = -999999;
    int bestI = 0, bestJ = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int currentSum = 0;

            for (int r = i - 1; r <= i + 1; r++) {
                for (int c = j - 1; c <= j + 1; c++) {
                    if (r >= 0 && r < N && c >= 0 && c < M) {
                        if (r != i || c != j) {
                            currentSum += numbers[r][c];
                        }
                        
                    }
                }
            }
            if (currentSum > maxSum) {
                maxSum = currentSum;
                bestI = i;
                bestJ = j;
            }
        }
    }

     printf("Масивът е:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", numbers[i][j]);
        }
        printf("\n");
    }

    printf("Числото, на което сбора от околните на него е най-голям е: %d\n", numbers[bestI][bestJ]);

    for(int i = 0; i < N; i++) {
        free(numbers[i]);
    }

    free(numbers);
}

void zad3() {
    int N, M, max_I = 0, min_I = 0;

    printf("Въведете размера на масива: ");
    scanf("%d %d", &N, &M);

    int** numbers = (int**)malloc(N * sizeof(int*));
    
    if(numbers == NULL) {
        printf("Неуспешно заделяне на памет!");
        return;
    }

    for(int i = 0; i < N; i++) {
        numbers[i] = (int*)malloc(M * sizeof(int));

        if(numbers[i] == NULL) {
            for(int k = 0; k < i; k++) {
                free(numbers[k]);
            }

            free(numbers);

            return;
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            printf("Въведете [%d][%d]: ", i, j);
            scanf("%d", &numbers[i][j]);
        }
    }

    int max_element = numbers[0][0], min_element = numbers[0][0];
    
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(numbers[i][j] > max_element) {
                max_element = numbers[i][j];
                max_I = i;
            }

            if(numbers[i][j] < min_element) {
                min_element = numbers[i][j];
                min_I = i;
            }
        }
    }

    printf("Минималното число: [%d] от ред %d\n", min_element, min_I);
    printf("Максималното число: [%d] от ред %d\n", max_element, max_I);
    printf("\n");

    int* tempRow = numbers[max_I];
    numbers[max_I] = numbers[min_I];
    numbers[min_I] = tempRow;

    printf("Масивът е:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", numbers[i][j]);
        }
        printf("\n");
    }

    for(int i = 0; i < N; i++) {
        free(numbers[i]);
    }

    free(numbers);
}

void zad4() {
     int N, M;

    printf("Въведете брой хора (N) и брой приятелства (M): ");
    scanf("%d %d", &N, &M);

    int* friend_counts = (int*)calloc(N + 1, sizeof(int));

    if(friend_counts == NULL) {
        printf("Неуспешно заделяне на памет!");
        return;
    }

    printf("Въведете %d двойки приятели (напр. 1 3):\n", M);
    for(int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        friend_counts[u]++; 
        friend_counts[v]++;
    }

    int query;
    printf("Въведете номер на човек, за да видите броя на приятелите му: ");
    scanf("%d", &query);

    if (query >= 1 && query <= N) {
        printf("Човек номер %d има %d приятели.\n", query, friend_counts[query]);
    } else {
        printf("Невалиден номер на човек.\n");
    }

    free(friend_counts);
}

int* add(int x, int* N, int* numbers) {
    int* temp_size = (int*)realloc(numbers, (*N + 1) * sizeof(int));

    if(temp_size == NULL) {
        printf("Неуспешно заделяне на памет!\n");
        return numbers; 
    }

    numbers = temp_size;
    numbers[*N] = x; 
    (*N)++;          
    
    return numbers;
}

int* delete_element(int x, int* N, int* numbers) {
    if (*N == 0) return numbers; 

    int new_size = 0;
    int i;
    
    for(i = 0; i < *N; i++) {
        if(numbers[i] != x) {
            numbers[new_size] = numbers[i];
            new_size++;
        }
    }

    if (new_size == 0) {
        free(numbers);
        *N = 0;
        return NULL;
    }

    if (new_size < *N) {
        int* temp_size = (int*)realloc(numbers, new_size * sizeof(int));
        if(temp_size != NULL) {
            numbers = temp_size;
        }
        *N = new_size;
    }

    return numbers;
}

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void smallest(int x, int N, int* numbers) {
    if (N == 0) {
        printf("Масивът е празен!\n");
        return;
    }
    if (x <= 0 || x > N) {
        printf("Грешка: X трябва да е между 1 и %d\n", N);
        return;
    }

    int* copy = (int*)malloc(N * sizeof(int));
    int i;
    for(i = 0; i < N; i++) {
        copy[i] = numbers[i];
    }

    qsort(copy, N, sizeof(int), compare);

    printf("-> %d-тото най-малко число е: %d\n", x, copy[x - 1]);
    
    free(copy);
}

void zad5() {
    int N = 0;
    int* numbers = NULL;
    int i;

    printf("Въведете начална дължина на редицата от числа (0 за празна): ");
    scanf("%d", &N);

    if(N > 0) {
        numbers = (int*)malloc(N * sizeof(int));
        if(numbers == NULL) {
            printf("Неуспешно заделяне на памет!\n");
            return;
        }

        for(i = 0; i < N; i++) {
            printf("Въведете число %d: ", i + 1);
            scanf("%d", &numbers[i]);
        }
    }

    int command, x;
    while(1) {
        printf("\n--- Меню ---\n");
        printf("1: add(x) - Добави число\n");
        printf("2: delete(x) - Изтрий число\n");
        printf("3: smallest(x) - Намери X-тото най-малко число\n");
        printf("4: Изход\n");
        printf("Изберете команда: ");
        scanf("%d", &command);

        if (command == 4) {
            printf("Излизане от програмата...\n");
            break;
        }

        printf("Въведете стойност за X: ");
        scanf("%d", &x);

        if (command == 1) {
            numbers = add(x, &N, numbers);
        } 
        else if (command == 2) {
            numbers = delete_element(x, &N, numbers);
        } 
        else if (command == 3) {
            smallest(x, N, numbers);
        } 
        else {
            printf("Невалидна команда!\n");
        }

        printf("Текущ масив: [");
        for(i = 0; i < N; i++) {
            printf("%d%s", numbers[i], (i < N - 1) ? ", " : "");
        }
        printf("]\n");
    }

    if(numbers != NULL) {
        free(numbers);
    }
}

int is_prime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

void zad6() {
    int N;

    printf("Въведете броя на елементите: ");
    scanf("%d", &N);

    int* arr1 = (int*)malloc(N * sizeof(int));

    if(arr1 == NULL) {
        printf("Неуспешно заделяне на памет!");
        return;
    }

    int prime_count = 0;

    for(int i = 0; i < N; i++) {
        printf("Въведете елемент %d: ", i + 1);
        scanf("%d", &arr1[i]);
        if (is_prime(arr1[i])) {
            prime_count++;
        }
    }

    int* arr2 = (int*)malloc(prime_count * sizeof(int));
    if(arr2 == NULL && prime_count > 0) {
        printf("Неуспешно заделяне на памет за втория масив!");
        free(arr1);
        return;
    }

    int new_size = 0;
    int p_idx = 0;

    for(int i = 0; i < N; i++) {
        if(is_prime(arr1[i])) {
            arr2[p_idx] = arr1[i];
            p_idx++;
        } else {
            arr1[new_size] = arr1[i];
            new_size++;
        }
    }

    if(new_size > 0) {
        arr1 = (int*)realloc(arr1, new_size * sizeof(int));
    }

    printf("\nМасив без простите числа: [");
    for (int i = 0; i < new_size; i++) {
        if(i != new_size - 1) {
            printf("%d, ", arr1[i]);
        }
        else {
            printf("%d]", arr1[i]);
        }
    }

    printf("\nМасив само с простите числа: [");
    for (int i = 0; i < prime_count; i++) {
        if(i != prime_count - 1) {    
            printf("%d, ", arr2[i]);
        }
        else {
            printf("%d]", arr2[i]);
        }
    }
    printf("\n");

    free(arr1);
    free(arr2);
}

void zad7() {
    int N, M;

    printf("Задайте размера на двумерния масив (поне 3x3): ");
    scanf("%d %d", &N, &M);

    if (N < 3 || M < 3) {
        printf("Грешка: Масивът трябва да е поне 3х3!\n");
        return;
    }

    int** numbers = (int**)malloc(N * sizeof(int*));

    if(numbers == NULL) {
        printf("Неуспешно задаване на памет!");
        return;
    }

    for(int i = 0; i < N; i++) {
        numbers[i] = (int*)malloc(M * sizeof(int));
        if(numbers[i] == NULL) {
            for(int k = 0; k < i; k++) {
                free(numbers[k]);
            }
            free(numbers);
            return;
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            printf("Въведете [%d][%d]: ", i, j);
            scanf("%d", &numbers[i][j]);
        }
    }

    int maxSum = -999999;
    int bestI = 0, bestJ = 0;

    for(int i = 0; i <= N - 3; i++) {
        for(int j = 0; j <= M - 3; j++) {
            int currentSum = 0;
            
            for(int r = 0; r < 3; r++) {
                for(int c = 0; c < 3; c++) {
                    currentSum += numbers[i + r][j + c];
                }
            }

            if(currentSum > maxSum) {
                maxSum = currentSum;
                bestI = i;
                bestJ = j;
            }
        }
    }

    printf("\nПодматрица 3x3 с максимална сума (%d):\n", maxSum);
    for(int r = 0; r < 3; r++) {
        for(int c = 0; c < 3; c++) {
            printf("%d ", numbers[bestI + r][bestJ + c]);
        }
        printf("\n");
    }

    for(int i = 0; i < N; i++) {
        free(numbers[i]);
    }

    free(numbers);
}

void zad8() {
    int N = 10;
    int* numbers = (int*)malloc(N * sizeof(int));

    if(numbers == NULL) {
        printf("Неуспешно заделяне на памет!");
        return;
    }

    printf("Въведете първоначалните 10 числа:\n");
    for(int i = 0; i < N; i++) {
        scanf("%d", &numbers[i]);
    }

    printf("Въвеждайте 'число позиция' (за спиране въведете само '0'):\n");
    while(1) {
        int input_num, pos;
        
        scanf("%d", &input_num);
        if(input_num == 0) {
            break;
        }
        
        scanf("%d", &pos);

        if(pos < 0 || pos > N) {
            printf("Грешка: Невалидна позиция! Трябва да е между 0 и %d\n", N);
            continue; 
        }

        int* temp = (int*)realloc(numbers, (N + 1) * sizeof(int));
        if(temp == NULL) {
            printf("Грешка при заделяне на памет!");
            free(numbers);
            return;
        }
        numbers = temp;

        for(int i = N; i > pos; i--) {
            numbers[i] = numbers[i - 1];
        }

        numbers[pos] = input_num;
        N++;
    }

    printf("Изход:\n");
    for(int i = 0; i < N; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    free(numbers);
}

int main() {

    int user_choice;

    printf("Въведете номера на задача, която искате (1 - 8): ");
    scanf("%d", &user_choice);
    printf("\n");

    switch(user_choice) { 
        case 1:
            printf("Задача 1:\n");
            printf("------------------------------\n");
            zad1();
            break;

        case 2:
            printf("Задача 2:\n");
            printf("------------------------------\n");
            zad2();
            break;

        case 3:
            printf("Задача 3:\n");
            printf("------------------------------\n");
            zad3();
            break;

        case 4:
            printf("Задача 4:\n");
            printf("------------------------------\n");
            zad4();
            break;

        case 5:
            printf("Задача 5:\n");
            printf("------------------------------\n");
            zad5();
            break;

        case 6:
            printf("Задача 6:\n");
            printf("------------------------------\n");
            zad6();
            break;

        case 7:
            printf("Задача 7:\n");
            printf("------------------------------\n");
            zad7();
            break;

        case 8:
            printf("Задача 8:\n");
            printf("------------------------------\n");
            zad8();
            break;

        default:
            printf("Невалиден избор. Моля, изберете число между 1 и 8.\n");

    }

    return 0;
}
