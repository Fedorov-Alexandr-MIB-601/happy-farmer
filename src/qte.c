#include "qte.h"
#include <stdio.h>
#include <stdlib.h>

#include "constants.h"
#include "utils.h"


float start_qte(char* message) {
	

	int count = 0;
	while (message[count] != '\0') {
		count++;
	}

	float result_return = 10000.0;

	char* buffer = malloc(32768 * sizeof(char));

	int bar_length = 118;
	float knob_speed = (float)rand_range(75, 100) / 3000.0;
	float knob = 0.0;
	uint8_t knob_forward = TRUE;

	uint8_t running = TRUE;
	while (running) {
		uint64_t now = get_time_ms();
		
		int indx = 0;

		for (int i = 0; i < 160 / 4; i++)
			buf_write(buffer, &indx, "\n");
		for (int i = 0; i < bar_length / 2 - count / 4; i++)
			buf_write(buffer, &indx, " ");
		buf_write(buffer, &indx, message);
		buf_write(buffer, &indx, COLOR_RESET"\n");

		
		//1. Ввод
		char key = read_key();
		if (key == 'z' || key == 'Z' || key == ' ') {
			running = FALSE;
			result_return = (0.5 - knob) * -2;
			break;
		}

		//2. Обработка
		if (knob_forward) {
			knob += knob_speed;
			if (knob >= 1.0) {
				running = FALSE;//улетел
				break;
			}
		}
		else {
			knob -= knob_speed;
			if (knob <= 0.0) {
				knob_forward = TRUE;
			}
		}

		//3. Рендер
		int middle_index = clamp((int)(0.5 * bar_length), 0, bar_length - 1);
		int knob_index = clamp((int)(knob * bar_length), 1, bar_length - 2);

		//0
		buf_write(buffer, &indx, "┌");
		for (int i = 0; i < bar_length; i++)
			buf_write(buffer, &indx, "─");
		buf_write(buffer, &indx, "┐\n");
		//
		//1
		buf_write(buffer, &indx, "│");
		for (int i = 0; i < middle_index - 4 - 10 - 20; i++)
			buf_write(buffer, &indx, " ");
		buf_write(buffer, &indx, COLOR_DARK_RED"____________________"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_YELLOW"──────────"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_GREEN"───<|>───"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_YELLOW"──────────"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_RED"____________________"COLOR_RESET);
		for (int i = middle_index + 1 + 4 + 10 + 20; i < bar_length; i++)
			buf_write(buffer, &indx, " ");
		buf_write(buffer, &indx, "│\n");
		//
		buf_write(buffer, &indx, "│");
		//2
		buf_write(buffer, &indx, COLOR_GRAY);
		for (int i = 0; i < knob_index - 1; i++)
			buf_write(buffer, &indx, "-");
		buf_write(buffer, &indx, COLOR_CYAN"<│>"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_GRAY);
		for (int i = knob_index + 1 + 1; i < bar_length; i++)
			buf_write(buffer, &indx, "-");
		buf_write(buffer, &indx, COLOR_RESET"│\n");
		//
		buf_write(buffer, &indx, COLOR_RESET"│");
		//3
		for (int i = 0; i < middle_index - 4 - 10 - 20; i++)
			buf_write(buffer, &indx, " ");
		buf_write(buffer, &indx, COLOR_DARK_RED"‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_YELLOW"──────────"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_GREEN"───<|>───"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_YELLOW"──────────"COLOR_RESET);
		buf_write(buffer, &indx, COLOR_DARK_RED"‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾"COLOR_RESET);
		for (int i = middle_index + 1 + 4 + 10 + 20; i < bar_length; i++)
			buf_write(buffer, &indx, " ");
		buf_write(buffer, &indx, COLOR_RESET"│\n");
		//
		buf_write(buffer, &indx, "└");
		for (int i = 0; i < bar_length; i++)
			buf_write(buffer, &indx, "─");
		buf_write(buffer, &indx, "┘");

		


		buf_write(buffer, &indx, "\0");


		printf("\033[H%s\n", buffer);
		fflush(stdout);

		// 4. TIMING (~60 FPS)
		sleep_ms(16);
	}

	free(buffer);
	return result_return;
}