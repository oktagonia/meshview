typedef
struct vec {
	float x, y, z;
} vec;

typedef
vec (*vecop)(vec v, void *aux);

vec makevec(float x, float y, float z);
vec trans(vec v, vec u);
vec scale(vec v, float c);
float dot(vec v, vec u);
float veclen(vec v);
vec normalize(vec v);
vec cross(vec v, vec u);
vec rotate(vec v, double theta, vec axis);
vec xtrans(vec v, void *aux);
vec ytrans(vec v, void *aux);
vec ztrans(vec v, void *aux);

typedef
struct rotdata {
	double angle;
	vec raxis;
} rotdata;

/* in the following aux is supposed to be rotdata */
vec xrotate(vec v, void *aux);
vec yrotate(vec v, void *aux);

typedef
struct face {
	int i, j, k;
} face;

face makeface(int i, int j, int k);

typedef
struct Mesh {
	int n; /* number of vertices */
	int m; /* number of faces */
	vec *vertices;
	face *faces;
} Mesh;

void initmesh(Mesh *mesh, int n, int m);
void meshapply(Mesh *mesh, vecop op, void *aux);
void loadmesh(char *file, Mesh *mesh);
void savemesh(char *file, Mesh mesh);
vec centroid(Mesh mesh);