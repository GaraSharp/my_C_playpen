/* 
 * title : mandel_zoom.c  -  Xt / Xaw program no shuusaku 
 *         mandelbrot set graphics / burning ship fractal wo egaku.
 * begin : 2026-04-30 01:07:46 
 * make  : gcc -o mandel_zoom mandel_zoom.c -lXaw -lXt -lX11 -lm
 *       : for Burnig ship, add -DBURNSHIP
 * 
 */

#include  <stdio.h>
#include  <stdlib.h>
#include  <X11/Intrinsic.h>
#include  <X11/StringDefs.h>
#include  <X11/Xaw/Cardinals.h>
#include  <X11/Xaw/Label.h>
#include  <X11/Xaw/Box.h>
#include  <math.h>
#include  <complex.h>
#include  <time.h>

#define  DEPTH     8
#define  WIDTH     640
#define  HEIGHT    640
#define  MAX_ITER  1024

//  prototypes
void  click_proc() ;
void  quit_proc() ;


//  Resources ;
//  Mouse motion calls Report() func.
//  Push Mouse button #3 for exit
String fallback_resources[] = {
    ".mandel_zoom.box.label.translations: #override\\n\
     <Btn1Up>:   Click()\\n\
     <Btn3Up>:   Quit()",
    NULL,
};

//  r\Report(), Quit() funcs definitions
XtActionsRec actions[] = {
    {"Click",     (XtActionProc)click_proc},
    {"Quit",      (XtActionProc)quit_proc},
};

//  Global Vars.

//  graphics view ports
double    xl = -4.0;  
double    xh =  4.0;  
double    yl = -4.0;  
double    yh =  4.0;  
//  magnify ratio
int       magnify = 4;

//  X window related vars.
XtAppContext  app_con;
Widget  toplevel, box, label;
Arg arg_list[5];
XSetWindowAttributes  attr;
XColor   xcol[DEPTH];
GC  gc;
Pixmap   pix;

/* allocate colors */
void
allocateColors(Widget w)
{
  Display *disp;
  XColor  xc_exact;
  char *col_name[] = { "black", "red", "green", "blue", "yellow", "magenta", "cyan", "white" } ;

  disp = XtDisplay(w);

  // Colour allocation with name
  for (int i = 0; i < 8; i++) {
    printf("alloc color : %s\n", col_name[i]);
    XAllocNamedColor(XtDisplay(w), DefaultColormap (XtDisplay(w), 0), col_name[i],  &xcol[i], &xc_exact);
  }

}

/*  draw Mandelbrot set graphics  */
void
drawMandelbrot()
{
  int  i, j, k;
  double re, im;
  __complex__ double  z, c;
  clock_t  begin_c, end_c;

  begin_c = clock();

  for (j = 0; j < HEIGHT; j++)
    for (i = 0; i < WIDTH; i++) {
      __real__ z = __imag__ z = 0.0;
      __real__ c =  i*(xh-xl)/WIDTH +xl;
      __imag__ c =  j*(yh-yl)/HEIGHT+yl;
      k = 0;
      while (k < MAX_ITER && cabs(z) < 4.0) {
#ifdef  BURNSHIP
          re = fabs(__real__ z);
          im = fabs(__imag__ z);
          __real__ z = re;
          __imag__ z = im;
#endif
        z = z*z + c;
         k++;
      }
      XSetForeground(XtDisplay(label), gc, xcol[k%8].pixel);
      XDrawPoint(XtDisplay(label), pix, gc, i, j);
//      XDrawPoint(XtDisplay(label), XtWindow(label), gc, i, j);
    }

    end_c = clock();
    printf("draw : %.14f %.14f %.14f %.14f [%ld msec]\n", xl, xh, yl, yh, 1000*(end_c - begin_c)/CLOCKS_PER_SEC);

}

//  mouse button event : zoom in/out at mouse pointer position 
void
click_proc()
{
    Window root, child;
    int  xp, yp, rx, ry;
    double  kk, dd;
    unsigned int mask;

    XQueryPointer(XtDisplay(label), XtWindow(label), &root, &child, &rx, &ry, &xp, &yp, &mask);
    //printf("mouse pos : %04d, %04d \n", xp, yp);

    //  zoom in/out range calcs
    if (mask & ShiftMask) {   //  zoom out if mouse #1 click with Shift key
        kk = xl + xp*(xh-xl)/WIDTH ;
        dd = (xh-xl)/2 * magnify ;
        xl = kk-dd ;  xh = kk+dd ;

        kk = yl + yp*(yh-yl)/HEIGHT ;
        dd = (yh-yl)/2 * magnify ;
        yl = kk-dd ;  yh = kk+dd ;
    } else {      //  zoom in if mouse #1 click without Shift key
        kk = xl + xp*(xh-xl)/WIDTH ;
        dd = (xh-xl)/2 / magnify ;
        xl = kk-dd ;  xh = kk+dd ;

        kk = yl + yp*(yh-yl)/HEIGHT ;
        dd = (yh-yl)/2 / magnify ;
        yl = kk-dd ;  yh = kk+dd ;
    }
    
    //  redraw graphix at updated range
    drawMandelbrot();

    //  remap pixmap on label widget
    XtSetArg(arg_list[0], XtNbitmap, pix);
    XtSetArg(arg_list[1], XtNinternational, True);
    XtSetArg(arg_list[2], XtNinternalWidth, 0);
    XtSetValues(label, arg_list, 3);

}

//  Quit 
void
quit_proc(Widget w, caddr_t *client_data, caddr_t *call_data)
{
    printf("this client exits normaly.\n");
    printf("thank you !\n");
    exit(0);
}


int
main(int argc, char *argv[])
{

  /* locale no tugou de, hituyou na 1 gyou */
  /* nani mo kangaezu, kou kaite okeba yoi rasii ... */
  XtSetLanguageProc(NULL, NULL, NULL);

  /* resource name wo 'Sample' to site, Xt kankyou wo shoki ka suru */
  /* kono sai, resource wo yomikomi, tekisetu na settei wo okonau */
  /* tatoeba, '-geometry ' nado no option mo shori sareru */
  toplevel = XtAppInitialize(&app_con, "mandel_label_2", NULL, ZERO,
			     &argc, argv, fallback_resources, NULL, ZERO);

  box = XtVaCreateManagedWidget("box", boxWidgetClass, toplevel,
                          NULL);

  /* Label wo moukeru */
  XtSetArg(arg_list[0], XtNinternational, True);
  XtSetArg(arg_list[1], XtNwidth,  WIDTH);
  XtSetArg(arg_list[2], XtNheight, HEIGHT);
  label = XtCreateWidget("label", labelWidgetClass, box, arg_list, 3);
  XtManageChild(label);

    XtAppAddActions(app_con, actions, XtNumber(actions));

  /* widget wo hyouji suru */
  XtRealizeWidget(toplevel);

  /* Window ya Pixmap no ID wo torikomu niha, Realize no ato de nai to */
  /* naranai. sono tame, gazou ha koko de egaku koto ni naru */

  /* pixmap wo tukuru */
  pix = XCreatePixmap(XtDisplay(label), XtWindow(label), WIDTH, HEIGHT,
                   DefaultDepth(XtDisplay(label), 0));
  gc = XCreateGC(XtDisplay(label), pix, 0, 0);

  XtSetArg(arg_list[0], XtNbitmap, pix);
  XtSetArg(arg_list[1], XtNinternational, True);
  XtSetArg(arg_list[2], XtNinternalWidth, 0);
  XtSetValues(label, arg_list, 3);

  /* ウィンドウマネージャーの介入を抑止する */
  /* （ウィンドウ枠を付けない、指定位置にウィンドウを置く為） */
#ifdef  OVERRIDE
  attr.override_redirect = True;
  XChangeWindowAttributes(XtDisplay(toplevel), XtWindow(toplevel), CWOverrideRedirect, &attr);
  XFlush(XtDisplay(toplevel));
  XMapWindow(XtDisplay(toplevel), XtWindow(toplevel));

  printf("set attr\n");
#endif  //  OVERRIDE

  /* pixel no atai wo youi site oku */
  allocateColors(label);

  /* Mandelbrot graphics wo egaku */
  drawMandelbrot(label);

  /* call back wo mati nagara, loop ni hairu */
  XtAppMainLoop(app_con);
}

