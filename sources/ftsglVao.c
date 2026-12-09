#include "ftsglVao.h"

t_ftsglVao ftsglVaoGen()
{
	t_ftsglVao	vao;

	glGenVertexArrays(1, &vao.addr);
	return (vao);
}

t_ftsglVao *ftsglVaoBind(t_ftsglVao *vao)
{
	if (NULL == vao)
		return (NULL);
	glBindVertexArray(vao->addr);
	return (vao);
}

t_ftsglVao	*ftsglVaoUnbind(t_ftsglVao *vao)
{
	GLint	bind_addr;

	if (NULL == vao)
		return (NULL);
	glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &bind_addr);
	if ((GLuint)bind_addr != vao->addr)
		return (NULL);
	glBindVertexArray(0);
	return (vao);
}

void	ftsglVaoDestroy(t_ftsglVao *vao)
{
	if (NULL == vao)
		return ;
	glDeleteVertexArrays(1, &vao->addr);
	return ;
}
