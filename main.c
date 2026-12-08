#define JPR_LIBMEM_IMPLEMENTATION
#define JPR_LIBSTR_IMPLEMENTATION
#define JPR_LIBFILE_IMPLEMENTATION
#include "libftsgl.h"

static void	key_callback(void *ptr, int key, int scancode, int action, int mods)
{
	(void)ptr;
	(void)scancode;
	(void)action;
	(void)mods;
	printf("key %d pressed\n", key);
	return ;
}

static void	window_close_callback(void *ptr)
{
	(void)ptr;
	printf("Window closed\n");
	return ;
}

static void	window_frame_buffer_size_callback(void *ptr, int w, int h)
{
	(void)ptr;
	if (w == 0 || h == 0)
		return ;
	glViewport(0, 0, w, h);
	return ;
}

int	main(void)
{
	t_ftsglContextInfo	info = {
		.width = 1080,
		.height = 720,
		.title = "ftsgl"
	};
	t_ftsglContext	*context = ftsglContextInit(info);
	if (NULL == context)
		return (FTSGL_FAILURE);
	ftsglSetKeyCallback(context, &key_callback);
	ftsglSetWindowCloseCallback(context, &window_close_callback);
	ftsglSetFrameBufferSizeCallback(context, &window_frame_buffer_size_callback);

	t_ftsglRenderer	*renderer = ftsglRendererCreate(context);
	if (NULL == renderer)
	{
		ftsglContextDestroy(context);
		return (FTSGL_FAILURE);
	}

	t_ftsglImage	*img = ftsglImageCreate("sample.png");
	if (NULL == img)
	{
		ftsglRendererDestroy(renderer);
		ftsglContextDestroy(context);
		return (FTSGL_FAILURE);
	}
	
	ftsglRendererPutImage(renderer, img, 10, 10);
	while(!glfwWindowShouldClose(context->win))
	{
		glfwPollEvents();
		ftsglRendererPresent(renderer);
		glfwSwapBuffers(context->win);
	}
	ftsglImageDestroy(img);
	ftsglRendererDestroy(renderer);
	ftsglContextDestroy(context);
	return (FTSGL_SUCCESS);
}
