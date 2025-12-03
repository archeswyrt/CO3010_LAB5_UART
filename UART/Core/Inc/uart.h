/*
 * uart.h
 *
 *  Created on: Nov 26, 2025
 *      Author: DELL
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include "main.h"

enum CommandType
{
	NONE,
	RST,
	OK
};

enum UartCommunicationState
{
	INIT,
	WAITING,
	SENDING,
	WAIT_ACK
};

enum CommandParserState
{
	CMD_WAIT,
	CMD_GET
};



#define MAX_BUFFER_SIZE 50

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern uint8_t buffer_flag;
extern uint8_t str[32];
extern uint8_t str_len;

extern uint32_t ADC_value;

extern enum CommandType command_data;
extern uint8_t command_flag;

extern enum UartCommunicationState FSM_UART_STATE;
extern enum CommandParserState FSM_CMD_PARSER_STATE;

void uart_callBack(uint8_t rxd);
void command_parser_fsm();
void uart_communiation_fsm();



#endif /* INC_UART_H_ */
