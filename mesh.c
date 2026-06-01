#include <u.h>
#include <libc.h>
#include <bio.h>
#include "mesh.h"

vec
makevec(float x, float y, float z)
{
	vec v;
	v.x = x;
	v.y = y;
	v.z = z;
	return v;
}

vec
trans(vec v, vec u)
{
	return makevec(v.x + u.x, v.y + u.y, v.z + u.z);
}

vec
scale(vec v, float c)
{
	return makevec(c * v.x, c * v.y, c * v.z);
}

float
dot(vec v, vec u)
{
	return v.x*u.x + v.y*u.y + v.z*u.z;
}

float
veclen(vec v)
{
	return sqrt(dot(v, v));
}

vec
normalize(vec v)
{
	return scale(v, 1/veclen(v));
}

vec
cross(vec v, vec u)
{
	vec w;
	w.x = v.y*u.z - v.z*u.y;
	w.y = v.z*u.x - v.x*u.z;
	w.z = v.x*u.y - v.y*u.x;
	return w;
}

vec
rotate(vec v, double theta, vec axis)
{
	float c, s;

	axis = normalize(axis);
	c = cos(theta);
	s = sin(theta);

	return trans(
		trans(scale(v, c), scale(cross(axis, v), s)),
		scale(axis, dot(axis, v) * (1-c)));
}

vec
yrotate(vec v, void* aux)
{
	rotdata *data = (rotdata*) aux;
	double angle = data->angle;
	vec raxis = data->raxis;
	vec y = makevec(0,1,0);
	return trans(rotate(trans(v, scale(raxis, -1)), angle, y), raxis);
}

vec
xrotate(vec v, void* aux)
{
	rotdata *data = (rotdata*) aux;
	double angle = data->angle;
	vec raxis = data->raxis;
	vec x = makevec(1,0,0);
	return trans(rotate(trans(v, scale(raxis, -1)), angle, x), raxis);
}

vec
ztrans(vec v, void *aux)
{
	float dz = *(float*) aux;
	vec u = v;
	u.z += dz;
	return u;
}

vec
xtrans(vec v, void *aux)
{
	float dx = *(float*) aux;
	vec u = v;
	u.x += dx;
	return u;
}

vec
ytrans(vec v, void *aux)
{
	float dy = *(float*) aux;
	vec u = v;
	u.y += dy;
	return u;
}

face 
makeface(int i, int j, int k)
{
	face f;
	f.i = i;
	f.j = j;
	f.k = k;
	return f;
}

void
initmesh(Mesh *mesh, int n, int m)
{
	mesh->n = n;
	mesh->m = m;
	mesh->vertices = (vec*) calloc(n, sizeof(vec));
	mesh->faces = (face*) calloc(m, sizeof(face));
}

void 
meshapply(Mesh *mesh, vecop op, void *aux)
{
	for (int i = 0; i < mesh->n; i++)
		mesh->vertices[i] = op(mesh->vertices[i], aux);
}

void
loadmesh(char *file, Mesh *mesh)
{
	Biobuf *b = Bopen(file, OREAD);
	mesh->n = 0;
	mesh->m = 0;
	char *line, *tok[16];
	int ntok, n = 0, m = 0;

	while ((line = Brdstr(b, '\n', 1)) != nil)
	{
		ntok = tokenize(line, tok, nelem(tok));
		
		if (ntok < 4) continue;
		if (strcmp(tok[0], "v") == 0) n++;
		if (strcmp(tok[0], "f") == 0) m++;
	}

	initmesh(mesh, n, m);
	Bseek(b, 0, 0);
	n = 0;
	m = 0;

	while ((line = Brdstr(b, '\n', 1)) != nil)
	{
		ntok = tokenize(line, tok, nelem(tok));
		
		if (ntok < 4)
			continue;

		if (strcmp(tok[0], "v") == 0)
			mesh->vertices[n++] = makevec(atof(tok[1]), 
								 	   atof(tok[2]), 
								            atof(tok[3]));

		if (strcmp(tok[0], "f") == 0)
		{
			face f = makeface(atoi(tok[1])-1,atoi(tok[2])-1,
						    atoi(tok[3])-1);
			mesh->faces[m++] = f;
		}

		free(line);
	}

	Bterm(b);
}

void
savemesh(char *file, Mesh mesh)
{
	int fd = create(file, OWRITE, 0664);
	vec v;
	face f;
	
	for (int i = 0; i < mesh.n; i++)
	{
		v = mesh.vertices[i];
		fprint(fd, "v %g %g %g\n", v.x, v.y, v.z);
	}

	for (int i = 0; i < mesh.m; i++)
	{
		f = mesh.faces[i];
		fprint(fd, "f %d %d %d\n", f.i+1, f.j+1, f.k+1);
	}

	close(fd);
}

vec centroid(Mesh mesh)
{
	vec c = makevec(0,0,0);
	for (int i = 0; i < mesh.n; i++)
		c = trans(c, mesh.vertices[i]);
	return scale(c, 1/mesh.n);
}
