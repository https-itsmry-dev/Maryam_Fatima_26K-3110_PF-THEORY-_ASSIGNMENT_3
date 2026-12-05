//Maryam_Fatima_26K-3110_PF-THEORY-_ASSIGNMENT_3
//Question 1

#include<stdio.h>
#include<stdlib.h>
#include<math.h>

struct Dot{
	int type;
	float x, y;
};

struct Line{
	int type;
	float x1, y1, x2, y2;
};

struct Triangle{
	int type;
	float x1, y1, x2, y2, x3, y3;
};

struct Square{
	int type;
	float x, y, side;
};

struct Rectangle{
	int type;
	float x, y, width, height;
};

float calculateProperty(void *shapePtr, int propertyType)
{
	int t;
	float ans = 0, a, b, c, s, cx, cy;
	t = *(int*)shapePtr;
	switch(t)
	{
		case 0:
		{
			struct Dot *d = (struct Dot*)shapePtr;
			if(propertyType==1)
			{
				ans = 0;
			}
			else if(propertyType==2)
			{
				ans = 0;
			}
			else
			{
				ans = sqrt(d->x*d->x + d->y*d->y);
			}
			break;
		}
		case 1:
		{
			struct Line *l = (struct Line*)shapePtr;
			if(propertyType==1)
			{
				ans = 0;
			}
			else if(propertyType==2)
			{
				ans = sqrt((l->x2-l->x1)*(l->x2-l->x1) + (l->y2-l->y1)*(l->y2-l->y1));
			}
			else
			{
				cx = (l->x1+l->x2)/2;
				cy = (l->y1+l->y2)/2;
				ans = sqrt(cx*cx + cy*cy);
			}
			break;
		}
		case 2:
		{
			struct Triangle *tr = (struct Triangle*)shapePtr;
			a = sqrt((tr->x2-tr->x1)*(tr->x2-tr->x1) + (tr->y2-tr->y1)*(tr->y2-tr->y1));
			b = sqrt((tr->x3-tr->x2)*(tr->x3-tr->x2) + (tr->y3-tr->y2)*(tr->y3-tr->y2));
			c = sqrt((tr->x1-tr->x3)*(tr->x1-tr->x3) + (tr->y1-tr->y3)*(tr->y1-tr->y3));
			if(propertyType==1)
			{
				s = (a+b+c)/2;
				ans = sqrt(s*(s-a)*(s-b)*(s-c));
			}
			else if(propertyType==2)
			{
				ans = a+b+c;
			}
			else
			{
				cx = (tr->x1+tr->x2+tr->x3)/3;
				cy = (tr->y1+tr->y2+tr->y3)/3;
				ans = sqrt(cx*cx + cy*cy);
			}
			break;
		}
		case 3:
		{
			struct Square *sq = (struct Square*)shapePtr;
			if(propertyType==1)
			{
				ans = sq->side*sq->side;
			}
			else if(propertyType==2)
			{
				ans = 4*sq->side;
			}
			else
			{
				cx = sq->x + sq->side/2;
				cy = sq->y + sq->side/2;
				ans = sqrt(cx*cx + cy*cy);
			}
			break;
		}
		case 4:
		{
			struct Rectangle *r = (struct Rectangle*)shapePtr;
			if(propertyType==1)
			{
				ans = r->width*r->height;
			}
			else if(propertyType==2)
			{
				ans = 2*(r->width+r->height);
			}
			else
			{
				cx = r->x + r->width/2;
				cy = r->y + r->height/2;
				ans = sqrt(cx*cx + cy*cy);
			}
			break;
		}
		default:
			printf("\nUnknown shape");
	}
	return ans;
}

int main(){
	void *shapes[5];
	int i;
	struct Dot *d;
	struct Line *l;
	struct Triangle *t;
	struct Square *s;
	struct Rectangle *r;
	
	printf("This program is written to calculate Area, Perimeter and Distance from Origin of different shapes");
	printf("\n================================================================================================");
	
	d = (struct Dot*)malloc(sizeof(struct Dot));
	l = (struct Line*)malloc(sizeof(struct Line));
	t = (struct Triangle*)malloc(sizeof(struct Triangle));
	s = (struct Square*)malloc(sizeof(struct Square));
	r = (struct Rectangle*)malloc(sizeof(struct Rectangle));
	if(d==NULL || l==NULL || t==NULL || s==NULL || r==NULL)
	{
		printf("\nMemory could not be allocated");
		return 1;
	}
	
	d->type = 0;
	printf("\n\nEnter x and y of the Dot: ");
	scanf("%f %f", &d->x, &d->y);
	
	l->type = 1;
	printf("\nEnter x1 y1 x2 y2 of the Line: ");
	scanf("%f %f %f %f", &l->x1, &l->y1, &l->x2, &l->y2);
	
	t->type = 2;
	printf("\nEnter x1 y1 x2 y2 x3 y3 of the Triangle: ");
	scanf("%f %f %f %f %f %f", &t->x1, &t->y1, &t->x2, &t->y2, &t->x3, &t->y3);
	
	s->type = 3;
	printf("\nEnter x y and side of the Square: ");
	scanf("%f %f %f", &s->x, &s->y, &s->side);
	
	r->type = 4;
	printf("\nEnter x y width and height of the Rectangle: ");
	scanf("%f %f %f %f", &r->x, &r->y, &r->width, &r->height);
	
	shapes[0] = d;
	shapes[1] = l;
	shapes[2] = t;
	shapes[3] = s;
	shapes[4] = r;
	
	for(i=0;i<5;i++)
	{
		if(i==0)
			printf("\n\nDot:");
		else if(i==1)
			printf("\n\nLine:");
		else if(i==2)
			printf("\n\nTriangle:");
		else if(i==3)
			printf("\n\nSquare:");
		else
			printf("\n\nRectangle:");
		printf("\nArea: %.2f", calculateProperty(shapes[i], 1));
		printf("\nPerimeter/Length: %.2f", calculateProperty(shapes[i], 2));
		printf("\nDistance from Origin: %.2f", calculateProperty(shapes[i], 3));
	}
	
	for(i=0;i<5;i++)
	{
		free(shapes[i]);
	}
	return 0;
}

