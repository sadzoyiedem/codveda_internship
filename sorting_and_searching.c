#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

long long comparisons = 0;

void bubble_sort(int arr[], int length);
void quick_sort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
int linear_search(const int arr[], int length, int target);
int binary_search(const int arr[], int length, int target);
void print_array(const char *label, const int arr[], int length);
void copy_array(int dest[], const int src[], int length);
int read_int(const char *prompt, int min, int max);
double elapsed_ms(clock_t start, clock_t end);
void benchmark(void);
void print_complexity_table(void);

int main(void)
{
  int *data = NULL;
  int *sorted = NULL;
  int length = 0;
  bool has_sorted = false;

  srand((unsigned) time(NULL));

  while (true)
  {
    printf("\n1. Create a new array\n");
    printf("2. Display array\n");
    printf("3. Bubble sort\n");
    printf("4. Quick sort\n");
    printf("5. Linear search\n");
    printf("6. Binary search\n");
    printf("7. Benchmark\n");
    printf("8. Time complexity summary\n");
    printf("0. Exit\n");

    int choice = read_int("Choose an option: ", 0, 8);

    if (choice == 0)
      break;

    if (choice >= 2 && choice <= 6 && data == NULL)
    {
      printf("Create an array first (option 1).\n");
      continue;
    }

    switch (choice)
    {
      case 1:
      {
        int n = read_int("Array size (1 - 100000): ", 1, 100000);
        free(data);
        free(sorted);
        data = malloc(n * sizeof(int));
        sorted = malloc(n * sizeof(int));
        if (data == NULL || sorted == NULL)
        {
          printf("Memory allocation failed.\n");
          return 1;
        }
        length = n;
        has_sorted = false;

        int mode = read_int("1 = enter values, 2 = random values: ", 1, 2);
        if (mode == 1)
        {
          for (int i = 0; i < length; i++)
          {
            char prompt[40];
            snprintf(prompt, sizeof(prompt), "Element %d: ", i + 1);
            data[i] = read_int(prompt, -1000000, 1000000);
          }
        }
        else
        {
          for (int i = 0; i < length; i++)
            data[i] = rand() % 1000;
        }

        if (length <= 100)
          print_array("Array", data, length);
        else
          printf("Created an array of %d elements.\n", length);
        break;
      }

      case 2:
        if (length <= 100)
          print_array("Array", data, length);
        else
          printf("Array too large to display (%d elements).\n", length);
        break;

      case 3:
      case 4:
      {
        copy_array(sorted, data, length);
        comparisons = 0;
        clock_t start = clock();
        if (choice == 3)
          bubble_sort(sorted, length);
        else
          quick_sort(sorted, 0, length - 1);
        clock_t end = clock();
        has_sorted = true;

        if (length <= 100)
        {
          print_array("Unsorted", data, length);
          print_array("Sorted  ", sorted, length);
        }
        printf("Comparisons: %lld | Time: %.3f ms\n", comparisons, elapsed_ms(start, end));
        break;
      }

      case 5:
      {
        int target = read_int("Value to search for: ", -1000000, 1000000);
        comparisons = 0;
        clock_t start = clock();
        int index = linear_search(data, length, target);
        clock_t end = clock();

        if (index != -1)
          printf("%d found at index %d.\n", target, index);
        else
          printf("%d not found.\n", target);
        printf("Comparisons: %lld | Time: %.3f ms\n", comparisons, elapsed_ms(start, end));
        break;
      }

      case 6:
      {
        if (!has_sorted)
        {
          printf("Array isn't sorted yet, sorting a copy with quick sort first.\n");
          copy_array(sorted, data, length);
          quick_sort(sorted, 0, length - 1);
          has_sorted = true;
        }
        int target = read_int("Value to search for: ", -1000000, 1000000);
        comparisons = 0;
        clock_t start = clock();
        int index = binary_search(sorted, length, target);
        clock_t end = clock();

        if (index != -1)
          printf("%d found at index %d of the sorted array.\n", target, index);
        else
          printf("%d not found.\n", target);
        printf("Comparisons: %lld | Time: %.3f ms\n", comparisons, elapsed_ms(start, end));
        break;
      }

      case 7:
        benchmark();
        break;

      case 8:
        print_complexity_table();
        break;
    }
  }

  free(data);
  free(sorted);
  return 0;
}

// O(n^2) - Quadratic time - This is because of the nested for loops as each loop has an O(n).
// O(n) if the array is already sorted because of the swapped check.
void bubble_sort(int arr[], int length)
{
  for (int i = 0; i < length; i++)
  {
    bool swapped = false;

    for (int j = 0; j < length - i - 1; j++)
    {
      comparisons++;
      if (arr[j] > arr[j+1])
      {
        int temp = arr[j];
        arr[j] = arr[j+1];
        arr[j+1] = temp;
        swapped = true;
      }
    }

    if (!swapped)
      break;
  }
}

// O(nlogn) - linear logarithmic time. We get the O(logn) from the recursion happening.
// Worst case is O(n^2) when the pivot is always the smallest or largest value.
void quick_sort(int arr[], int low, int high)
{
  if (low < high)
  {
    int p = partition(arr, low, high); // O(n) - linear time
    quick_sort(arr, low, p - 1);
    quick_sort(arr, p + 1, high);
  }
}

int partition(int arr[], int low, int high)
{
  int pivot = arr[high];
  int i = low;

  for (int j = low; j < high; j++)
  {
    comparisons++;
    if (arr[j] < pivot)
    {
      int temp = arr[i];
      arr[i] = arr[j];
      arr[j] = temp;
      i++;
    }
  }

  int temp = arr[i];
  arr[i] = arr[high];
  arr[high] = temp;

  return i;
}

// O(n) - linear time
int linear_search(const int arr[], int length, int target)
{
  for (int i = 0; i < length; i++)
  {
    comparisons++;
    if (arr[i] == target)
      return i;
  }
  return -1;
}

// O(logn) - logarithmic time, the range is halved each time. Array must be sorted.
int binary_search(const int arr[], int length, int target)
{
  int low = 0;
  int high = length - 1;

  while (low <= high)
  {
    int mid = low + (high - low) / 2;

    comparisons++;
    if (arr[mid] == target)
      return mid;
    else if (arr[mid] < target)
      low = mid + 1;
    else
      high = mid - 1;
  }
  return -1;
}

void print_array(const char *label, const int arr[], int length)
{
  printf("%s: [", label);
  for (int i = 0; i < length; i++)
    printf(" %d%s", arr[i], i < length - 1 ? "," : "");
  printf(" ]\n");
}

void copy_array(int dest[], const int src[], int length)
{
  for (int i = 0; i < length; i++)
    dest[i] = src[i];
}

double elapsed_ms(clock_t start, clock_t end)
{
  return (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

int read_int(const char *prompt, int min, int max)
{
  int value;
  int c;

  while (true)
  {
    printf("%s", prompt);
    if (scanf("%d", &value) == 1 && value >= min && value <= max)
    {
      while ((c = getchar()) != '\n' && c != EOF);
      return value;
    }
    printf("Invalid input. Enter a whole number between %d and %d.\n", min, max);
    while ((c = getchar()) != '\n' && c != EOF);
    if (c == EOF)
      exit(1);
  }
}

void benchmark(void)
{
  int sizes[] = {100, 1000, 5000, 20000};
  int count = sizeof(sizes) / sizeof(sizes[0]);

  printf("\n%-8s | %-24s | %-24s\n", "Size", "Bubble sort", "Quick sort");
  printf("%-8s | %-12s %-11s | %-12s %-11s\n", "", "comparisons", "ms", "comparisons", "ms");
  printf("---------+--------------------------+-------------------------\n");

  for (int s = 0; s < count; s++)
  {
    int n = sizes[s];
    int *a = malloc(n * sizeof(int));
    int *b = malloc(n * sizeof(int));
    if (a == NULL || b == NULL)
    {
      printf("Memory allocation failed.\n");
      free(a);
      free(b);
      return;
    }

    for (int i = 0; i < n; i++)
      a[i] = rand() % 100000;
    copy_array(b, a, n);

    comparisons = 0;
    clock_t t1 = clock();
    bubble_sort(a, n);
    clock_t t2 = clock();
    long long bubble_cmp = comparisons;

    comparisons = 0;
    clock_t t3 = clock();
    quick_sort(b, 0, n - 1);
    clock_t t4 = clock();
    long long quick_cmp = comparisons;

    printf("%-8d | %-12lld %-11.3f | %-12lld %-11.3f\n",
           n, bubble_cmp, elapsed_ms(t1, t2), quick_cmp, elapsed_ms(t3, t4));

    int target = a[n - 1] + 1;
    comparisons = 0;
    linear_search(a, n, target);
    long long linear_cmp = comparisons;
    comparisons = 0;
    binary_search(a, n, target);
    long long binary_cmp = comparisons;
    printf("         | search, value not present: linear = %lld, binary = %lld\n", linear_cmp, binary_cmp);

    free(a);
    free(b);
  }
}

void print_complexity_table(void)
{
  printf("\n%-14s | %-10s | %-10s | %-10s\n", "Algorithm", "Best", "Average", "Worst");
  printf("---------------+------------+------------+-----------\n");
  printf("%-14s | %-10s | %-10s | %-10s\n", "Bubble sort", "O(n)", "O(n^2)", "O(n^2)");
  printf("%-14s | %-10s | %-10s | %-10s\n", "Quick sort", "O(nlogn)", "O(nlogn)", "O(n^2)");
  printf("%-14s | %-10s | %-10s | %-10s\n", "Linear search", "O(1)", "O(n)", "O(n)");
  printf("%-14s | %-10s | %-10s | %-10s\n", "Binary search", "O(1)", "O(logn)", "O(logn)");
}