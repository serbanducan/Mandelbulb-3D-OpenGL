#include "VAO.h"

VAO::VAO() {

	glGenVertexArrays(1, &ID);

}

void VAO::LinkVBO(GLuint layout, GLuint numComponents, GLenum type, int stride, void* offset) {

	glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
	glEnableVertexAttribArray(layout);

}

void VAO::Bind() {

	glBindVertexArray(ID);

}

void VAO::Unbind() {

	glBindVertexArray(0);

}

void VAO::Delete() {

	glDeleteVertexArrays(1, &ID);

}