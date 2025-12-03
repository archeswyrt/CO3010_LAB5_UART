/*
 * software_timer.c
 *
 *  Created on: Nov 26, 2025
 *      Author: DELL
 */
#include "software_timer.h"

#define MAX_TIMER 10

int timer_counter[MAX_TIMER];
int timer_flag[MAX_TIMER];

void setTimer(int index, int duration)
{
	timer_counter[index] = duration / MAX_TIMER;
	timer_flag[index] = 0;
}

void timerRun(){
	for(int i = 0; i < MAX_TIMER; i++)
	{
		if(timer_counter[i] > 0)
		{
			timer_counter[i]--;
			if(timer_counter[i] <= 0)
			{
				timer_flag[i] = 1;
			}
		}
	}
}

int IsTimeExpired(int index)
{
	if(timer_flag[index] == 1){
		return 1;
	}
	return 0;
}


