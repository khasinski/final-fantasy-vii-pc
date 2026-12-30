#ifndef PORT_WINDOW_PICTURE_H
#define PORT_WINDOW_PICTURE_H

// Shows g_MenuPicture over the game.

void WindowPictureInit(void); // before the window exists
void WindowPictureUpdate(void); // sends the picture as it is now, for the size of the window
void WindowPictureHide(void);

#endif
