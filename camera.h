typedef
struct Camera {
	vec pos;
	vec forward, top, right;
	vec target;
} Camera;

void initcamera(Camera *cam, vec target);
vec cameracoord(Camera cam, vec p);
vec screencoord(Camera cam, vec p);
void orbityaw(Camera *cam, double angle);
void orbitpitch(Camera *cam, double angle);
void dolly(Camera *cam, float amount);
void pan(Camera *cam, vec disp);