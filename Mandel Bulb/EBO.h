#include <GL/glew.h>

class EBO {

public:
	GLuint ID;
	EBO(unsigned int* indices, int size);

	void Bind();
	void Unbind();
	void Delete();

};