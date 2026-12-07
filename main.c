#define JPR_LIBMEM_IMPLEMENTATION
#define JPR_LIBSTR_IMPLEMENTATION
#define JPR_LIBFILE_IMPLEMENTATION
#include "libftsgl.h"

int	main(void)
{
	t_ftsglWindow	*window = ftsglWindowCreate(1080, 720, "ftsgl");
	if (NULL == window)
		return (FTSGL_FAILURE);

	t_ftsglRenderer	*renderer = ftsglRendererCreate(window);
	if (NULL == renderer)
	{
		ftsglWindowDestroy(window);
		return (FTSGL_FAILURE);
	}
	glfwSetWindowUserPointer(window->win, renderer);

	while(!glfwWindowShouldClose(window->win))
	{
		glfwPollEvents();
		ftsglRendererPresent(renderer);
	}
	ftsglRendererDestroy(renderer);
	ftsglWindowDestroy(window);
	return (FTSGL_SUCCESS);
}
