#ifndef PASSENGER_QUEUE_H
#define PASSENGER_QUEUE_H

#define MAX_PASSENGER_NAME_LENGTH 64

// Return status codes
#define SUCCESS 0
#define INVALID_INPUT_PARAMETER -1
#define MEMORY_ALLOCATION_ERROR -2
#define INVALID_QUEUE_OPERATION -3

// Passenger structure (linked list node)
typedef struct Passenger
{
    int ID;
    char name[MAX_PASSENGER_NAME_LENGTH];
    struct Passenger *next;
} Passenger;

// Passenger Queue structure
typedef struct
{
    Passenger *head;
    Passenger *tail;
} PassengerQueue;

// Function declarations
PassengerQueue *createQueue();
int addPassenger(PassengerQueue *pQueue, int ID, char passengerName[], int isPriority);
int getPassengerCount(PassengerQueue *pQueue);
int peekAtHeadPassenger(PassengerQueue *pQueue, Passenger *p);
int removePassengerAtHead(PassengerQueue *pQueue, Passenger *p);
int removePassengerAtTail(PassengerQueue *pQueue, Passenger *p);
int clearQueue(PassengerQueue *pQueue);

#endif
