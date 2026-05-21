#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <ctype.h>

int main(void)
{
	int i, j, k = 0;
	unsigned long white, black, green, blue, red;

	/* add declaration here if you need */

	/* declaration for X11 */
	Display *d;
	Window  w;
	GC  gc;
	Colormap    cmap;
	XColor  color,exact;
	XEvent event;

	/* -------------------------------------------
	Output the image to your display.
  	Do not change the program in the following!! 
	------------------------------------------- */

	d = XOpenDisplay(NULL);
	//vis = DefaultVisual(d, 0);
	//depth = DefaultDepth(d, 0);
	white = WhitePixel(d, 0);
	black = BlackPixel(d, 0);

	/* create a window */
	w = XCreateSimpleWindow(d, DefaultRootWindow(d), 100, 100, 350, 350,
	    0, black, white);

	gc = XCreateGC(d, w, 0, 0);
	XSelectInput(d, w, ExposureMask | KeyPressMask);
	XMapWindow(d, w);
	cmap = DefaultColormap(d, 0);
	XAllocNamedColor(d, cmap, "green", &color, &exact );
	green = color.pixel;
	XAllocNamedColor(d, cmap, "red", &color, &exact );
	red = color.pixel;
	XAllocNamedColor(d, cmap, "blue", &color, &exact );
	blue = color.pixel;


	for(i = 0; i < 256; i++){
		for(j = 0; j < 256; j++){
			if(i < 100){
				XSetForeground(d, gc, green);
				XDrawPoint(d, w, gc, i+50,j+50);
			}
			else if(i < 200){
				XSetForeground(d, gc, red);
				XDrawPoint(d, w, gc, i+50,j+50);
			}
			else{
				XSetForeground(d, gc, blue);
				XDrawPoint(d, w, gc, i+50,j+50);
			}
		}
	}
	XFlush(d);

	while(1){
		XNextEvent(d, &event);
		switch(event.type){
		case KeyPress:
			if(HitKey(&event)==0) break;
		}
	}
	return 0;
}

HitKey(event)
XKeyEvent   *event;
{
	KeySym  key;
	char    ch;
	int i;

	XLookupString(event, &ch, 1, &key, NULL);
	switch(key)
	{
	case XK_q:
		exit(0);
		break;
	}
}
