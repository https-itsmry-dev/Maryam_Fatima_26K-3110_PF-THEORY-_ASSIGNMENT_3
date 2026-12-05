//Maryam_Fatima_26K-3110_PF-THEORY-_ASSIGNMENT_3
//Question 2
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char *argv[]){
	FILE *fp;
	int n, g, i, j, k, x, y, count, gen;
	int **curr_grid;
	int **next_grid;
	int **temp;
	
	printf("This program is written to run Conway's Game of Life from a file");
	printf("\n=================================================================");
	
	if(argc!=2)
	{
		printf("\nError: Please give the input file name. Example: ./a.out input.txt");
		return 1;
	}
	
	fp = fopen(argv[1], "r");
	if(fp==NULL)
	{
		printf("\nError: File could not be opened");
		return 1;
	}
	
	fscanf(fp, "%d", &n);
	fscanf(fp, "%d", &g);
	
	curr_grid = (int**)malloc(n*sizeof(int*));
	next_grid = (int**)malloc(n*sizeof(int*));
	for(i=0;i<n;i++)
	{
		curr_grid[i] = (int*)malloc(n*sizeof(int));
		next_grid[i] = (int*)malloc(n*sizeof(int));
	}
	
	for(i=0;i<n;i++)
	{
		for(j=0;j<n;j++)
		{
			fscanf(fp, "%1d", &curr_grid[i][j]);
		}
	}
	fclose(fp);
	
	printf("\nInitial Grid:\n");
	for(i=0;i<n;i++)
	{
		for(j=0;j<n;j++)
		{
			printf("%d ", curr_grid[i][j]);
		}
		printf("\n");
	}
	
	for(gen=1;gen<=g;gen++)
	{
		for(i=0;i<n;i++)
		{
			for(j=0;j<n;j++)
			{
				count = 0;
				for(x=i-1;x<=i+1;x++)
				{
					for(y=j-1;y<=j+1;y++)
					{
						if(x>=0 && x<n && y>=0 && y<n)
						{
							if(!(x==i && y==j))
							{
								count = count + curr_grid[x][y];
							}
						}
					}
				}
				if(curr_grid[i][j]==1)
				{
					if(count<2)
						next_grid[i][j] = 0;
					else if(count==2 || count==3)
						next_grid[i][j] = 1;
					else
						next_grid[i][j] = 0;
				}
				else
				{
					if(count==3)
						next_grid[i][j] = 1;
					else
						next_grid[i][j] = 0;
				}
			}
		}
		temp = curr_grid;
		curr_grid = next_grid;
		next_grid = temp;
		
		printf("\nGeneration %d:\n", gen);
		for(i=0;i<n;i++)
		{
			for(k=0;k<n;k++)
			{
				printf("%d ", curr_grid[i][k]);
			}
			printf("\n");
		}
	}
	
	for(i=0;i<n;i++)
	{
		free(curr_grid[i]);
		free(next_grid[i]);
	}
	free(curr_grid);
	free(next_grid);
	return 0;
}

