#include "sort.h"

/**
 * swap_ints - Swaps two integers and prints the full array
 * @array: Full array to print
 * @size: Number of elements in @array
 * @a: First element
 * @b: Second element
 */
static void swap_ints(int *array, size_t size, int *a, int *b)
{
	int tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
	print_array(array, size);
}

/**
 * lomuto_partition - Partitions a subarray using Lomuto scheme
 * @array: Full array
 * @size: Number of elements in @array
 * @low: Starting index of partition
 * @high: Ending index (pivot) of partition
 *
 * Return: Final index of the pivot
 */
static size_t lomuto_partition(int *array, size_t size, size_t low, size_t high)
{
	int pivot;
	size_t i, j;

	pivot = array[high];
	i = low;

	for (j = low; j < high; j++)
	{
		if (array[j] < pivot)
		{
			if (i != j && array[i] != array[j])
				swap_ints(array, size, &array[i], &array[j]);
			i++;
		}
	}
	if (i != high && array[i] != array[high])
		swap_ints(array, size, &array[i], &array[high]);

	return (i);
}

/**
 * quick_sort_rec - Recursively sorts partitions of an array
 * @array: Full array
 * @size: Number of elements in @array
 * @low: Starting index
 * @high: Ending index
 */
static void quick_sort_rec(int *array, size_t size, size_t low, size_t high)
{
	size_t pivot_idx;

	if (low >= high)
		return;

	pivot_idx = lomuto_partition(array, size, low, high);

	if (pivot_idx > low)
		quick_sort_rec(array, size, low, pivot_idx - 1);
	if (pivot_idx < high)
		quick_sort_rec(array, size, pivot_idx + 1, high);
}

/**
 * quick_sort - Sorts an array of integers in ascending order using
 *              the Quick sort algorithm (Lomuto partition scheme)
 * @array: Array of integers to sort
 * @size: Number of elements in @array
 */
void quick_sort(int *array, size_t size)
{
	if (!array || size < 2)
		return;

	quick_sort_rec(array, size, 0, size - 1);
}
