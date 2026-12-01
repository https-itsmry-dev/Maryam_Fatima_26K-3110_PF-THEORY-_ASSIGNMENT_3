//Maryam_Fatima_26K-3110_PF-THEORY-_ASSIGNMENT_3

#include<stdio.h>
#include<stdlib.h>

struct Book{
	int id;
	char title[100];
	float price;
	int quantity;
};

struct Book *allocateBooks(int n)
{
	struct Book *b;
	b = (struct Book*)malloc(n*sizeof(struct Book));
	return b;
}

void inputBooks(struct Book *books, int n)
{
	int i;
	for(i=0;i<n;i++)
	{
		printf("\nBook %d:", i+1);
		printf("\nEnter ID: ");
		scanf("%d", &books[i].id);
		printf("Enter Title: ");
		scanf(" %[^\n]", books[i].title);
		printf("Enter Price: ");
		scanf("%f", &books[i].price);
		printf("Enter Quantity: ");
		scanf("%d", &books[i].quantity);
	}
}

void displayBooks(struct Book *books, int n)
{
	int i;
	printf("\n%-6s%-25s%-10s%s", "ID", "Title", "Price", "Qty");
	for(i=0;i<n;i++)
	{
		printf("\n%-6d%-25s%-10.2f%d", books[i].id, books[i].title, books[i].price, books[i].quantity);
	}
	printf("\n");
}

float calculateTotalValue(struct Book *books, int n)
{
	int i;
	float total = 0;
	for(i=0;i<n;i++)
	{
		total = total + books[i].price*books[i].quantity;
	}
	return total;
}

int findMostExpensive(struct Book *books, int n)
{
	int i, max = 0;
	for(i=1;i<n;i++)
	{
		if(books[i].price>books[max].price)
		{
			max = i;
		}
	}
	return max;
}

float calculateMedianPrice(struct Book *books, int n)
{
	float *p;
	float temp, median;
	int i, j;
	p = (float*)malloc(n*sizeof(float));
	if(p==NULL)
	{
		printf("\nMemory could not be allocated");
		return 0;
	}
	for(i=0;i<n;i++)
	{
		p[i] = books[i].price;
	}
	for(i=0;i<n-1;i++)
	{
		for(j=0;j<n-1-i;j++)
		{
			if(p[j]>p[j+1])
			{
				temp = p[j];
				p[j] = p[j+1];
				p[j+1] = temp;
			}
		}
	}
	if(n%2==1)
	{
		median = p[n/2];
	}
	else
	{
		median = (p[n/2-1]+p[n/2])/2;
	}
	free(p);
	return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount)
{
	int i, order;
	float cost, total = 0;
	*reorderCount = 0;
	for(i=0;i<n;i++)
	{
		if(books[i].quantity<5)
		{
			order = 10-books[i].quantity;
			cost = order*books[i].price*0.8;
			printf("\n%s - order %d copies - Rs. %.2f", books[i].title, order, cost);
			total = total + cost;
			*reorderCount = *reorderCount + 1;
		}
	}
	return total;
}

int main(){
	int n, max, count;
	float total, median, reorder;
	struct Book *books;
	
	printf("This program is written to manage the inventory of a bookshop");
	printf("\n==============================================================");
	
	printf("\nEnter the number of books: ");
	scanf("%d", &n);
	while(n<=0)
	{
		printf("Invalid number, it must be greater than zero. Enter again: ");
		scanf("%d", &n);
	}
	
	books = allocateBooks(n);
	if(books==NULL)
	{
		printf("\nMemory could not be allocated");
		return 1;
	}
	
	inputBooks(books, n);
	displayBooks(books, n);
	
	total = calculateTotalValue(books, n);
	max = findMostExpensive(books, n);
	median = calculateMedianPrice(books, n);
	
	printf("\nTotal inventory value: Rs. %.2f", total);
	printf("\nMost expensive book: %s (Rs. %.2f)", books[max].title, books[max].price);
	printf("\nMedian price: Rs. %.2f", median);
	
	printf("\n\nReorder report (stock below 5, restock to 10 copies):");
	reorder = calculateReorderCost(books, n, &count);
	if(count==0)
	{
		printf("\nNo books need to be reordered.");
	}
	else
	{
		printf("\nBooks to reorder: %d", count);
		printf("\nTotal reorder cost: Rs. %.2f", reorder);
	}
	
	free(books);
	return 0;
}

