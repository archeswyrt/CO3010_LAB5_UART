/*
 * uart.c
 *
 *  Created on: Nov 26, 2025
 *      Author: DELL
 */
#include "uart.h"

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;
uint8_t str[32];
uint8_t str_len = 0;

uint32_t ADC_value = 0;

enum CommandType command_data = NONE;
uint8_t command_flag = 0;

enum UartCommunicationState FSM_UART_STATE = INIT;
enum CommandParserState FSM_CMD_PARSER_STATE = CMD_WAIT;

void uart_callBack(uint8_t rxd)
{
	temp = rxd;
	if (rxd == '\b')		//handle backspace
	{
		if(index_buffer > 0) index_buffer--;
	}
	else
	{
		buffer[index_buffer++] = rxd;
		buffer_flag = 1;
	}

	if (index_buffer == MAX_BUFFER_SIZE) index_buffer = 0;
}

void command_parser_fsm()
{
	switch (FSM_CMD_PARSER_STATE) {
		case CMD_WAIT:

			if (temp == '!') // Change state: CMD_GET
			{
				index_buffer = 0;
				FSM_CMD_PARSER_STATE = CMD_GET;
			}
			break;
		case CMD_GET:

			if(temp == '!')
			{
				index_buffer = 0;
			}

			if(temp == '#') // Change state: CMD_WAIT
			{
				if(buffer[0] == 'R' && buffer[1] == 'S'  && buffer[2] == 'T' && buffer[3] == '#')
				{
					command_data = RST;
					command_flag = 1;
				}
				else if(buffer[0] == 'O' && buffer[1] == 'K'  && buffer[2] == '#')
				{
					command_data = OK;
					command_flag = 1;
				}
				FSM_CMD_PARSER_STATE = CMD_WAIT;
			}
			break;
		default:
			break;
	}
}

void uart_communiation_fsm()
{
	switch (FSM_UART_STATE) {
		case INIT:

			if(1) // Change state: WAITING
			{
				FSM_UART_STATE = WAITING;
			}
			break;
		case WAITING:

			if(command_flag == 1 && command_data == RST) // Change state: SENDING
			{
				ADC_value = HAL_ADC_GetValue(&hadc1);//read adc value
				str_len = sprintf((char *)str, "!ADC=%ld#\r\n", ADC_value);

				HAL_UART_Transmit(&huart2, str, str_len , HAL_MAX_DELAY);//

				command_flag = 0;
				FSM_UART_STATE = SENDING;
			}
			break;
		case SENDING:
			//HAL_UART_Transmit(&huart2, str, sizeof(str) , HAL_MAX_DELAY);

			if (1) // Change state: WAIT_ACK
			{
				FSM_UART_STATE = WAIT_ACK;
				setTimer(1, 3000);
			}
			break;

		case WAIT_ACK:

			if (command_flag == 1 && command_data == OK) // Change state: WAITING
			{
				FSM_UART_STATE = WAITING;
				command_flag = 0;
			}
			if(command_flag == 1 && command_data == RST)
			{
				ADC_value = HAL_ADC_GetValue(&hadc1);		//Read ADC
				str_len = sprintf((char *)str, "!ADC=%ld#\r\n", ADC_value);	//Transform to string

				HAL_UART_Transmit(&huart2, str, str_len , HAL_MAX_DELAY);	//Transmit to virtual terminal

				FSM_UART_STATE = SENDING;
				command_flag = 0;				//Done command
			}
			else if (IsTimeExpired(1)) // Change state: SENDING (resend)
			{
				HAL_UART_Transmit(&huart2, str, str_len , HAL_MAX_DELAY);	//Transmit to virtual terminal
				FSM_UART_STATE = SENDING;
			}
			break;
		default:
			break;
	}
}

