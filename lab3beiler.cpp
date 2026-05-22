#include <allegro5\allegro.h>
#include <allegro5\allegro_font.h>
#include <allegro5\allegro_ttf.h>
#include <allegro5\allegro_primitives.h>	
#include <allegro5\allegro_native_dialog.h> 

int main(void)
{

	/* Initializes the display pointer to NULL. */
	ALLEGRO_DISPLAY* Screen = NULL;

	/* If Allegro fails to initialize, an error message will print out indicating the situation. */
	if (!al_init())
	{
		al_show_native_message_box(NULL, "Error!", "Allegro has failed to initialize.", 0, 0, ALLEGRO_MESSAGEBOX_ERROR);
		return -1;
	}

	/* Setting the width and height of screen display. */
	int width = 840, height = 600;
	/* Creates screen display of the assigned width and height. */
	Screen = al_create_display(width, height);
	/* If the screen couldn't be created, an error message will print out indicating the situation. */
	if (Screen == NULL)
	{
		al_show_native_message_box(Screen, "Error!", "Failed to create the display.", 0, 0, ALLEGRO_MESSAGEBOX_ERROR);
		return -1;
	}

	/* Booleans for drawing and whether the display will close are initialized to false. */
	bool draw = false, done = false;
	/* Initializing the coordinates to center of the screen. */
	int pos_x = width / 2;
	int pos_y = height / 2;


	/* Initialies the event queue pointer to NULL. */
	ALLEGRO_EVENT_QUEUE* event_queue = NULL;


	/* Installs add-ons for primitives, font, and TrueType Frane */
	al_init_primitives_addon();
	al_init_font_addon();
	al_init_ttf_addon();

	/* Sets the font pointer to a 24-point AppleGaramond font. */
	ALLEGRO_FONT* font24 = al_load_font("AppleGaramond.ttf", 24, 0);
	/* Event queue created. */
	event_queue = al_create_event_queue();

	/* Registers screen's event source with event queue. */
	al_register_event_source(event_queue, al_get_display_event_source(Screen));
	/* Sets the initial screen background color to gray. */
	al_clear_to_color(al_map_rgb(127, 127, 127));

	/* Error message will print if mouse is not initialized/installed. */
	if (!al_install_mouse()) {
		al_show_native_message_box(Screen, "Error!", "Failed to initialize the mouse!\n.", 0, 0, ALLEGRO_MESSAGEBOX_ERROR);
		return -1;
	}

	/* Registers mouse's event source with event queue. */
	al_register_event_source(event_queue, al_get_mouse_event_source());

	//al_hide_mouse_cursor(display);

	/* Simulation loop. */
	while (!done)
	{
		/* Event created. */
		ALLEGRO_EVENT ev;

		/* Adds event to the queue. */
		al_wait_for_event(event_queue, &ev);
		/* Closing the display. */
		if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
		{
			done = true;
		}
		/* Detects when the mouse is pushed. */
		else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
		{
			if (ev.mouse.button & 1)
			{
				draw = true;
				/* Variables storing the click location coordinates. */
				pos_x = ev.mouse.x;
				pos_y = ev.mouse.y;
			}
		}


		if (draw)
		{
			/* Makes the screen background white and text black when the upper left quadrant is clicked on. */
			if (pos_x <= 420 && pos_x >= 0 && pos_y >= 0 && pos_y <= 300) {
				al_draw_filled_rectangle(0, 0, 840, 600, al_map_rgb(255, 255, 255));
				al_draw_textf(font24, al_map_rgb(0, 0, 0), pos_x, pos_y, ALLEGRO_ALIGN_LEFT, "The mouse is located at = %i / %i", pos_x, pos_y);
				al_flip_display();
			}
			/* Makes the screen background black and text white when the upper right quadrant is clicked on. */
			else if (pos_x > 420 && pos_x <= 840 && pos_y >= 0 && pos_y <= 300) {
				al_draw_filled_rectangle(0, 0, 840, 600, al_map_rgb(0, 0, 0));
				al_draw_textf(font24, al_map_rgb(255, 255, 255), pos_x, pos_y, ALLEGRO_ALIGN_LEFT, "The mouse is located at = %i / %i", pos_x, pos_y);
				al_flip_display();
			}
			/* Makes the screen background blue and text yellow when the lower left quadrant is clicked on. */
			else if (pos_x <= 420 && pos_x >= 0 && pos_y > 300 && pos_y <= 600) {
				al_draw_filled_rectangle(0, 0, 840, 600, al_map_rgb(0, 0, 255));
				al_draw_textf(font24, al_map_rgb(255, 255, 0), pos_x, pos_y, ALLEGRO_ALIGN_LEFT, "The mouse is located at = %i / %i", pos_x, pos_y);
				al_flip_display();
			}
			/* Makes the screen background yellow and text blue when the lower right quadrant is clicked on. */
			else {
				al_draw_filled_rectangle(0, 0, 840, 600, al_map_rgb(255, 255, 0));
				al_draw_textf(font24, al_map_rgb(0, 0, 255), pos_x, pos_y, ALLEGRO_ALIGN_LEFT, "The mouse is located at = %i / %i", pos_x, pos_y);
				al_flip_display();
			}

			draw = false;
		}

		al_clear_to_color(al_map_rgb(0, 0, 0));
	}

	/* Deallocates memory for event queue. */
	al_destroy_event_queue(event_queue);
	/* Deallocates memory for display. */
	al_destroy_display(Screen);						//destroy our display object
	system("pause");
	return 0;
}