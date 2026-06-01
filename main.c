#include <u.h>
#include <libc.h>
#include <draw.h>
#include <event.h>
#include <bio.h>
#include <keyboard.h>

#include "mesh.h"
#include "camera.h"

Mesh mesh;
Camera camera;
Image *back;

Point
vecpt(vec v)
{
	vec u;
	int width, height;
	Point p;

	width = Dx(screen->r);
	height = Dy(screen->r);
	u  = screencoord(camera, v);

	p.x = (width/2) * (u.x + 1);
	p.y = (height/2) * (u.y + 1);

	return addpt(screen->r.min, p);
}

void
eresized(int new)
{
	getwindow(display, Refnone);
}

void
drawface(Image *im, Point *pts, face f)
{
	Point p[3];
	int cross;

	p[0] = pts[f.i];
	p[1] = pts[f.j];
	p[2] = pts[f.k];

	cross = (p[1].x - p[0].x)*(p[2].y-p[0].y)
		- (p[1].y - p[0].y) * (p[2].x - p[0].x);

	if (cross <= 0)
		return;

	poly(im, p, 3, Endsquare, Endsquare, 0, display->white, ZP);
}

void
redraw(void)
{
	Point *pts = calloc(mesh.n, sizeof(Point));

	for (int i = 0; i < mesh.n; i++)
		pts[i] = vecpt(mesh.vertices[i]);

	draw(back, back->r, display->black, nil, ZP);

	for (int i = 0; i < mesh.m; i++)
		drawface(back, pts, mesh.faces[i]);

	draw(screen, screen->r, back, nil, screen->r.min);
	flushimage(display, 1);
	free(pts);
}

void 
handlekbd(Event e)
{
	double theta = PI / 20;
	float ds = 0.01;

	switch (e.kbdc) {
	case Kdel:
		exits(0);
	case Kright:
		orbityaw(&camera, theta);
		redraw();
		break;
	case Kleft:
		orbityaw(&camera, -theta);
		redraw();
		break;
	case Kup:
		orbitpitch(&camera, theta);
		redraw();
		break;
	case Kdown:
		orbitpitch(&camera, -theta);
		redraw();
		break;
	case 'e':
		dolly(&camera, ds);
		redraw();
		break;
	case 'r':
		dolly(&camera, -ds);
		redraw();
		break;
	case 'w':
		pan(&camera, scale(camera.top, ds));
		redraw();
		break;
	case 's':
		pan(&camera, scale(camera.top, -ds));
		redraw();
		break;
	case 'd':
		pan(&camera, scale(camera.right, ds));
		redraw();
		break;
	case 'a':
		pan(&camera, scale(camera.right, -ds));
		redraw();
		break;
	}
}

void
main(int argc, char** argv)
{
	Event e;
	ulong timer, ev;
	
	if (initdraw(nil, nil, "purple square") < 0)
		sysfatal("initdraw: %r");

	back = allocimage(display, screen->r, screen->chan, 0, DWhite);
	if (back == nil)
		sysfatal("allocimage back :%r");

	einit(Emouse | Ekeyboard);
	timer = etimer(0, 1000/5);

	loadmesh(argv[1], &mesh);
	// vec center = centroid(mesh);
	initcamera(&camera, centroid(mesh));

	redraw();

	double angle = PI/10;

	while (1)
	{
		ev = event(&e);

		if (ev == Ekeyboard)
			handlekbd(e);

		if (ev != timer) 
			continue;
		
		/*
		print("cam.pos = (%g, %g, %g)\n", camera.pos.x, camera.pos.y, camera.pos.z);
		orbityaw(&camera, center, angle);
		redraw();*/
	}
}