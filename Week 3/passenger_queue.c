#include <stdlib.h> 
#include <string.h> 
#include "passenger_queue.h" 
#include <stdio.h> 


PassengerQueue *createQueue()
{
   
   PassengerQueue *pQueue = NULL;
   
   pQueue = (PassengerQueue*)malloc(sizeof(PassengerQueue));
   if(pQueue == NULL)
   {
      return NULL;
   }

   pQueue->head=NULL;
   pQueue->tail=NULL;
   return pQueue;

}

//should add a passenger to the front or end of the queue depending on inputs provided
int addPassenger(PassengerQueue *pQueue, int ID, char passengerName[], int isPriority)
{
   if(pQueue == NULL)
   {
      return INVALID_INPUT_PARAMETER;
   }

   if ((ID<1) || (ID > 88801))
   {
      return INVALID_INPUT_PARAMETER;
   }

   Passenger *newPassenger = (Passenger*)malloc(sizeof(Passenger));

      if(newPassenger == NULL)
      {
         return MEMORY_ALLOCATION_ERROR;
      }

      newPassenger->ID = ID;
      strcpy(newPassenger->name, passengerName);
      newPassenger->next=NULL;


      //Empty Queue
      if (pQueue->head=NULL)
      {
         pQueue->head=newPassenger;
         pQueue->tail=newPassenger;
         return SUCCESS;
      }

      //Priority Passenger
      if(isPriority)
      {
         newPassenger->next = pQueue->head;
         pQueue->head = newPassenger;
      }

      else{
         newPassenger->next=pQueue->tail;
         pQueue->tail= newPassenger;
      }

      return SUCCESS;

}


//find the total passenger count

int getPassengerCount(PassengerQueue *pQueue)
{
   if(pQueue == NULL)
   {
      return INVALID_INPUT_PARAMETER;
   }

   int count = 0;
   Passenger *current = pQueue->head; //current reffers to the first thing in the Q

   while (current!=NULL) //loops until current = NULL (only the last node will = null)
   {
      count++;
      current = current->next; //current becomes the next node
   }

   return count;
}

//copy the information of the passenger at the front of the Q
int peekAtHeadPassenger(PassengerQueue *pQueue, Passenger *p)
{


   //check if received valid pointer to stack
   if(pQueue == NULL)
      return INVALID_INPUT_PARAMETER;

   //check if p is a valid variable   
   if(p==NULL)
      return INVALID_INPUT_PARAMETER;

   //check if the Q is empty
   if(pQueue->head == NULL)
      return INVALID_INPUT_PARAMETER;

   //copys value of node to the variable p
   p->ID = pQueue->head->ID;
   //checks if pointer exceeds max length 
   strncpy(p->name, pQueue->head->name, MAX_PASSENGER_NAME_LENGTH -1);
   
   //appends 0 if the name is too long
   p->name[MAX_PASSENGER_NAME_LENGTH - 1] = '\0';

   p->next = NULL;

   return SUCCESS;


}

//function to delete the head of the Q
int removePassengerAtHead(PassengerQueue *pQueue, Passenger *p)
{

   //check if we can excute the function
   if(pQueue == NULL)
      return INVALID_INPUT_PARAMETER;

   if(p == NULL)
      return INVALID_INPUT_PARAMETER;

   if (pQueue->head==NULL)
      return INVALID_QUEUE_OPERATION;


   //create pointer temp that points to the q head
   Passenger *temp = pQueue->head;

   //moves the head forward
   pQueue->head = temp->next;
   
   //if Q is empty remove head
   if(pQueue->head == NULL)
      pQueue->tail = NULL;
   
   free(temp);
   return SUCCESS;
   
}

//function to remove passenger at bottom of que
int removePassengerAtTail(PassengerQueue *pQueue, Passenger *p)
{
   if(pQueue == NULL || p == NULL)
      return INVALID_INPUT_PARAMETER;

   if(pQueue->head == NULL)
      return INVALID_QUEUE_OPERATION;

   Passenger *current = pQueue->head;
   Passenger *previous = NULL;

   //case1 - only 1 passenger in Q
   if(pQueue->head == pQueue->tail)
   {
      free(current);
      pQueue->head = NULL;
      pQueue->tail = NULL;

      return SUCCESS;
   }

   //case2 - more than 1 passenger (need to find the last node)
   while(current->next != pQueue->tail)
   {
      current = current->next;
   }

   //current now points to second last passenger
   previous = current;

   Passenger *temp = pQueue->tail; //passenger to remove

   //Update tail

   pQueue->tail = previous;
   previous->next = NULL;

   free(temp);
   
   return SUCCESS;

}

//resets the Q
int clearQ(PassengerQueue *pQueue)
{
   if (pQueue == NULL)
      return INVALID_INPUT_PARAMETER;

   while(pQueue->head!=NULL)
   {
      Passenger *temp = pQueue->head;
      pQueue->head=pQueue->head->next;
      free(temp);
   }

   free(pQueue);
   return SUCCESS;
   
}









