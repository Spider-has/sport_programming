#include <cstddef>
#include <iostream>
#include <new>

void print_arr(int *arr, size_t n)
{
  std::cout << "\n";
  for (size_t i = 0; i < n; i++)
  {
    std::cout << arr[i] << " ";
  }
  std::cout << "\n";
}

void swap(int &a, int &b)
{
  int temp = a;
  a = b;
  b = temp;
}

size_t hoare_partition_scheme(int *arr, size_t left, size_t right)
{
  int pivotI = left;
  size_t newL = left + 1;
  size_t newR = right;
  while (newR > newL)
  {
    while (newL <= newR && arr[newL] <= arr[pivotI])
    {
      newL++;
    }
    while (newR >= newL && arr[newR] >= arr[pivotI])
    {
      newR--;
    }
    if (newR > newL)
    {
      swap(arr[newL], arr[newR]);
    }
  }
  swap(arr[pivotI], arr[newR]);
  return newR;
}

size_t lomuto_partition(int *arr, size_t left, size_t right)
{
  int pivot = arr[right];
  size_t i = left;

  for (size_t j = left; j < right; j++)
  {
    if (arr[j] <= pivot)
    {
      swap(arr[j], arr[i]);
      i++;
    }
  }
  swap(arr[i], arr[right]);
  return i;
}

void quick_sort(int *arr, size_t left, size_t right)
{
  if (left < right)
  {
    // size_t pivotI = hoare_partition_scheme(arr, left, right);
    size_t pivotI = lomuto_partition(arr, left, right);
    if (pivotI > left)
    {
      quick_sort(arr, left, pivotI - 1);
    }
    if (pivotI < right)
    {
      quick_sort(arr, pivotI + 1, right);
    }
  }
}

int main()
{

  size_t n = 0;
  int *arr;

  std::cin >> n;

  try
  {
    arr = new int[n];
  }
  catch (std::bad_alloc &e)
  {
    std::cerr << "bad alloc error\n";
    return 2;
  }

  for (size_t i = 0; i < n; i++)
  {
    std::cin >> arr[i];
  }

  print_arr(arr, n);

  quick_sort(arr, 0, n - 1);

  print_arr(arr, n);
}
