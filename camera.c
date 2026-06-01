#include <u.h>
#include <libc.h>
#include "mesh.h"
#include "camera.h"

void buildframe(Camera *cam)
{
	vec t, p;
	t = makevec(0,1,0);
	cam->forward =normalize(cam->forward);
	p = scale(cam->forward, -dot(cam->forward, t));
	cam->top = normalize(trans(t, p));
	cam->right = cross(cam->top, cam->forward);
}

void
initcamera(Camera *cam, vec target)
{
	cam->target = target;
	cam->pos = trans(target, makevec(0,0,-0.2));
	cam->forward = trans(target, scale(cam->pos, -1));
	buildframe(cam);
}

vec
cameracoord(Camera cam, vec p)
{
	vec q = trans(p, scale(cam.pos,-1));
	return makevec(dot(cam.right, q), dot(cam.top, q), dot(cam.forward, q));
}

vec 
screencoord(Camera cam, vec p)
{
	vec q = cameracoord(cam, p);
	return makevec(q.x / q.z, q.y / q.z, 0);
}

void
orbityaw(Camera *cam, double angle)
{
	vec q, up;

	up = cam->top;
	q = trans(cam->pos, scale(cam->target, -1));
	q = rotate(q, angle, up);

	cam->pos = trans(cam->target, q);
	cam->forward = normalize(trans(cam->target, scale(cam->pos, -1)));
	cam->right = normalize(rotate(cam->right, angle, up));
	cam->top = normalize(cross(cam->forward, cam->right));
}

void
orbitpitch(Camera *cam, double angle)
{
	vec q;

	q = trans(cam->pos, scale(cam->target, -1));
	q = rotate(q, angle, cam->right);

	cam->pos = trans(cam->target, q);
	cam->forward = normalize(trans(cam->target, scale(cam->pos, -1)));
	cam->top = normalize(rotate(cam->top, angle, cam->right));
	cam->right =normalize(cross(cam->top, cam->forward));
	cam->top = normalize(cross(cam->forward, cam->right));
}

void
dolly(Camera *cam, float amount)
{
	vec q;
	float dist, newdist;

	q = trans(cam->pos, scale(cam->target, -1));
	dist = veclen(q);
	newdist = dist - amount;
	if (newdist < 0.05) 
		newdist = 0.05;

	cam->pos = trans(cam->target, scale(normalize(q), newdist));
	cam->forward = normalize(trans(cam->target, scale(cam->pos, -1)));
}

void
pan(Camera *cam, vec disp)
{
	cam->pos = trans(cam->pos, disp);
	cam->target = trans(cam->target, disp);
}