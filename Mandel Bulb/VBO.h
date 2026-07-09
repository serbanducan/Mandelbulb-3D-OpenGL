#include <GL/glew.h>

class VBO {

public:
	GLuint ID;
	VBO(float* vertices, int size);

	void Bind();
	void Unbind();
	void Delete();

};