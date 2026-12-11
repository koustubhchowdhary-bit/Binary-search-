#include <stdio.h>

void binary_search(int [], int , int);
void print_index(int [], int, int); 
void rem_element(int [], int*, int);

int main() {
    int len, n;
    //Taking the length of array from the user
    printf("Enter the number of elements: ");
    scanf("%d", &len);

    if (len == 0) {
        printf("Invalid length");
        return 0;
    }

    //Defining the array and taking array's elements input from user
    int arr[len];
    for (int i = 0; i < len; i++) {
        printf("Enter %d element: ", i + 1);
        scanf("%d", &arr[i]);
    }

    //Checking for repeated elements and if exist, we will remove it
    for (int i = 0; i < len; i++) {
        int count = 0;
        for (int j = i+1; j < len; j++) {
            if (arr[i] == arr[j]) {
                count++;
            }
        }
        if (count > 0) {
            rem_element(arr, &len, i);
        }
    }

    //Taking the element to be searched in the list from the user
    printf("Enter the element to search: ");
    scanf("%d", &n);

    //Sorting the array in ascending order
    for (int j = 0; j < len-1; j++) {
        for (int i = 0; i < len-1; i++) {
            if (arr[i+1] < arr[i]) {
                int a = arr[i+1];
                arr[i+1] = arr[i];
                arr[i] = a;
            }
        }
    }

    //Printing the sorted array
    printf("The sorted array is \n[");
    for (int i = 0; i < len; i++) {
        if (i == len-1) {
            printf("%d]\n", arr[i]);
            break;
        }
        printf("%d, ", arr[i]);
    }
    
    binary_search(arr, len, n);
    return 0;
}

//Function to remove repeated elements
//Takes array, pointer pointing to it's length and the first occurence of repeated element as parameter
void rem_element(int arr[], int *len, int index){
    for (int i = index+1; i < *len; i++) {
        if (arr[index] == arr[i]) {
            for (int j = i; j < (*len)-1; j++) {
                arr[j] = arr[j+1];
            }
            (*len)--, i--;
        }
    }
}


//Function to print the index of element which is already present in the array
//Takes array, it's length and number to find as parameter
void print_index(int arr[], int len, int n) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == n) {
            printf("Element found at position %d.", i+1);
            return;
        }
    }
}

//Function to apply binary search using recursion
//Takes array, it's length and number to find as parameter
void binary_search(int arr[], int len, int n) {

    //Giving base condition to stop recursion
    if (len == 1 && n != arr[0]) {
        printf("Element not in the list.");
        return;
    } else if (len == 1 && n == arr[0]) {
        printf("Element is here.\n");
        print_index(arr, len, n);
        return;
    }

    //Depending on the length of the array, we will tackle each differently
    if (len & 1) {
        //Odd length
        int arr1[len/2];
        //Number of elements on both sides of middle element, at index len/2, is same, so we are making new array arr1 to store the other half of elements 
        if (n > arr[len/2]) {
            for (int i = 0; i < len/2; i++) {
                arr1[i] = arr[len/2 + 1 + i];
            }
            binary_search(arr1, len/2, n);
        } else if (n < arr[len/2]) {
            for (int i = 0; i < len/2; i++) {
                arr1[i] = arr[i];
            }
            binary_search(arr1, len/2, n);
        } else {
            //If element is found, we will call print_index function
            printf("Element found.\n");
            print_index(arr, len, n);
        }
    } else {
        //Even length 
        //Number of elements greater than len/2 is (len/2 - 1) and less than is (len/2), so according making arrays,
        if (n > arr[len/2]) {
            int arr1[len/2 - 1];
            for (int i = 0 ; i < len/2 - 1; i++) {
                arr1[i] = arr[len/2 + 1 + i];
            }
            binary_search(arr1, len/2 - 1, n);
        } else if (n < arr[len/2]) {
            int arr1[len/2];
            for (int i = 0; i < len/2; i++) {
                arr1[i] = arr[i];
            }
            binary_search(arr1, len/2, n);
        } else {
            //If element is found, we will call print_index function
            printf("Element found.\n");
            print_index(arr, len, n);
        }
    }
}