#include <windows.h>		// Header File For Windows
#include <gl.h>			// Header File For The OpenGL32 Library
#include <glu.h>			// Header File For The GLu32 Library
#include <cmath>
#include "Core/SceneManager.h"
#include "Systems/Camera.h"
#include "Systems/CollisionManager.h"

#pragma comment(lib, "opengl32.lib") // to link OpenGL 
#pragma comment(lib, "glu32.lib")    

HDC			hDC = NULL;		// Private GDI Device Context
HGLRC		hRC = NULL;		// Permanent Rendering Cntext
HWND		hWnd = NULL;		// Holds Our Window Handle
HINSTANCE	hInstance;		// Holds The Instance Of The Application

bool	keys[256];			// Array Used For The Keyboard Routine
bool	active = TRUE;			// Window Active Flag Set To TRUE By Default
bool	fullscreen = FALSE;	// Fullscreen Flag Set To Fullscreen Mode By Default

SceneManager sceneManager;
Camera camera;
CollisionManager collisionManager;

void SetGameCursorVisible(bool visible)
{
	int state;
	do
	{
		state = ShowCursor(visible ? TRUE : FALSE);
	} while (visible ? (state < 0) : (state >= 0));
}

void RegisterRawMouse(HWND window)
{
	RAWINPUTDEVICE device;
	device.usUsagePage = 0x01;
	device.usUsage = 0x02;
	device.dwFlags = RIDEV_NOLEGACY;
	device.hwndTarget = window;
	RegisterRawInputDevices(&device, 1, sizeof(device));
}

LRESULT	CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// Declaration For WndProc

GLvoid ReSizeGLScene(GLsizei width, GLsizei height)		// Resize And Initialize The GL Window
{
	if (height == 0)										// Prevent A Divide By Zero By
	{
		height = 1;										// Making Height Equal One
	}

	glViewport(0, 0, width, height);						// Reset The Current Viewport

	glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
	glLoadIdentity();									// Reset The Projection Matrix

	// Calculate The Aspect Ratio Of The Window
	gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 300.0f);

	glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
	glLoadIdentity();									// Reset The Modelview Matrix
}


int InitGL(GLvoid)										// All Setup For OpenGL Goes Here
{
	glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
	glClearColor(0.04f, 0.24f, 0.40f, 1.0f);			// Underwater Background
	glClearDepth(1.0f);									// Depth Buffer Setup
	glEnable(GL_DEPTH_TEST);							// Enables Depth Testing
	glDepthFunc(GL_LEQUAL);								// The Type Of Depth Testing To Do
	glEnable(GL_NORMALIZE);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculations

	sceneManager.Init();

	// Register scene objects as horizontal circular obstacles for the camera.
	collisionManager.Init();
	const std::vector<Rock>& rocks = sceneManager.GetRocks();
	for (size_t i = 0; i < rocks.size(); ++i)
	{
		const float* rockPosition = rocks[i].GetPosition();
		collisionManager.AddCircle(
			rockPosition[0],
			rockPosition[2],
			rocks[i].GetCollisionRadius(),
			rockPosition[1],
			rockPosition[1] + rocks[i].height);
	}

	const std::vector<Coral>& corals = sceneManager.GetCorals();
	for (size_t i = 0; i < corals.size(); ++i)
	{
		const float* coralPosition = corals[i].GetPosition();
		// Coral branches spread outward, so use a conservative horizontal radius.
		collisionManager.AddCircle(
			coralPosition[0],
			coralPosition[2],
			corals[i].size * 0.70f,
			coralPosition[1],
			coralPosition[1] + corals[i].size);
	}

	const CentralSquare& square = sceneManager.GetCentralSquare();
	const float* squarePosition = square.GetPosition();
	collisionManager.AddCircle(
		squarePosition[0],
		squarePosition[2],
		square.GetFountainCollisionRadius(),
		0.0f,
		3.25f);

	const std::vector<Rock>& borderRocks = square.GetBorderRocks();
	for (size_t i = 0; i < borderRocks.size(); ++i)
	{
		const float* borderRockPosition = borderRocks[i].GetPosition();
		collisionManager.AddCircle(
			squarePosition[0] + borderRockPosition[0],
			squarePosition[2] + borderRockPosition[2],
			borderRocks[i].GetCollisionRadius(),
			borderRockPosition[1],
			borderRockPosition[1] + borderRocks[i].height);
	}

	const std::vector<Coral>& borderCorals = square.GetBorderCorals();
	for (size_t i = 0; i < borderCorals.size(); ++i)
	{
		const float* borderCoralPosition = borderCorals[i].GetPosition();
		collisionManager.AddCircle(
			squarePosition[0] + borderCoralPosition[0],
			squarePosition[2] + borderCoralPosition[2],
			borderCorals[i].size * 0.70f,
			squarePosition[1] + borderCoralPosition[1],
			squarePosition[1] + borderCoralPosition[1] + borderCorals[i].size);
	}

	// The eight decorative pillars around the central square.
	const float squarePi = 3.1415926535f;
	const float pillarAngles[8] = { 22.0f, 68.0f, 112.0f, 158.0f,
		202.0f, 248.0f, 292.0f, 338.0f };
	for (int i = 0; i < 8; ++i)
	{
		const float angle = pillarAngles[i] * squarePi / 180.0f;
		collisionManager.AddCircle(
			squarePosition[0] + (square.GetPlazaRadius() + 0.1f) * std::cos(angle),
			squarePosition[2] + (square.GetPlazaRadius() + 0.1f) * std::sin(angle),
			0.45f,
			0.0f,
			1.03f);
	}

	// Solid side walls and lamp posts along the four pathways.
	const float pathStart = square.GetPlazaRadius() - 0.35f;
	const float pathLength = 30.0f;
	const float pathHalfWidth = 6.4f * 0.5f;
	const float wallOffset = pathHalfWidth + 0.18f;
	const float lampOffset = pathHalfWidth + 0.45f;
	const float pathCenterDistance = pathStart + pathLength * 0.5f;
	const float lampDistance = pathStart + 1.2f;
	const float pathHalfLength = pathLength * 0.5f;

	// -Z and +Z pathways.
	collisionManager.AddBox(squarePosition[0] - wallOffset,
		squarePosition[2] - pathCenterDistance, 0.18f, pathHalfLength, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] + wallOffset,
		squarePosition[2] - pathCenterDistance, 0.18f, pathHalfLength, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] - wallOffset,
		squarePosition[2] + pathCenterDistance, 0.18f, pathHalfLength, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] + wallOffset,
		squarePosition[2] + pathCenterDistance, 0.18f, pathHalfLength, 0.0f, 0.20f);

	// +X and -X pathways.
	collisionManager.AddBox(squarePosition[0] + pathCenterDistance,
		squarePosition[2] - wallOffset, pathHalfLength, 0.18f, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] + pathCenterDistance,
		squarePosition[2] + wallOffset, pathHalfLength, 0.18f, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] - pathCenterDistance,
		squarePosition[2] - wallOffset, pathHalfLength, 0.18f, 0.0f, 0.20f);
	collisionManager.AddBox(squarePosition[0] - pathCenterDistance,
		squarePosition[2] + wallOffset, pathHalfLength, 0.18f, 0.0f, 0.20f);

	const float lampRadius = 0.25f;
	const float lampTop = 1.80f;
	// Lamp posts at the beginning of each pathway, matching DrawPathway().
	collisionManager.AddCircle(squarePosition[0] - lampOffset,
		squarePosition[2] - lampDistance, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] + lampOffset,
		squarePosition[2] - lampDistance, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] + lampDistance,
		squarePosition[2] - lampOffset, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] + lampDistance,
		squarePosition[2] + lampOffset, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] - lampDistance,
		squarePosition[2] - lampOffset, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] - lampDistance,
		squarePosition[2] + lampOffset, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] - lampOffset,
		squarePosition[2] + lampDistance, lampRadius, 0.0f, lampTop);
	collisionManager.AddCircle(squarePosition[0] + lampOffset,
		squarePosition[2] + lampDistance, lampRadius, 0.0f, lampTop);
	camera.SetCollisionManager(&collisionManager);

	return TRUE;										// Initialization Went OK
}

int DrawGLScene(GLvoid)									// Here's Where We Do All The Drawing
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	camera.Update(keys, 0.016f);
	camera.ApplyView();

	// ÅØáÇÞ / ÅÚÇÏÉ ÇáÕÇÑæÎ
	if (keys['L'] || keys['l'])
		sceneManager.LaunchRocket();
	if (keys['R'] || keys['r'])
		sceneManager.ResetRocket();

	// ÊÔÛíá / ÅíÞÇÝ ÇáÚÌáÉ ÇáÏæøÇÑÉ ÈáãÓÉ æÇÍÏÉ
	static bool fWasDown = false;
	bool fDown = (keys['F'] || keys['f']);
	if (fDown && !fWasDown)
		sceneManager.ToggleFerrisWheel();
	fWasDown = fDown;

	sceneManager.Update(0.016f);
	sceneManager.Draw();

	return TRUE;
}

GLvoid KillGLWindow(GLvoid)								// Properly Kill The Window
{
	if (fullscreen)										// Are We In Fullscreen Mode?
	{
		ChangeDisplaySettings(NULL, 0);					// If So Switch Back To The Desktop
	}
	SetGameCursorVisible(true);

	if (hRC)											// Do We Have A Rendering Context?
	{
		if (!wglMakeCurrent(NULL, NULL))					// Are We Able To Release The DC And RC Contexts?
		{
			MessageBox(NULL, "Release Of DC And RC Failed.", "SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		}

		if (!wglDeleteContext(hRC))						// Are We Able To Delete The RC?
		{
			MessageBox(NULL, "Release Rendering Context Failed.", "SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		}
		hRC = NULL;										// Set RC To NULL
	}

	if (hDC && !ReleaseDC(hWnd, hDC))					// Are We Able To Release The DC
	{
		MessageBox(NULL, "Release Device Context Failed.", "SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hDC = NULL;										// Set DC To NULL
	}

	if (hWnd && !DestroyWindow(hWnd))					// Are We Able To Destroy The Window?
	{
		MessageBox(NULL, "Could Not Release hWnd.", "SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hWnd = NULL;										// Set hWnd To NULL
	}

	if (!UnregisterClass("OpenGL", hInstance))			// Are We Able To Unregister Class
	{
		MessageBox(NULL, "Could Not Unregister Class.", "SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hInstance = NULL;									// Set hInstance To NULL
	}
}

BOOL CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag)
{
	GLuint		PixelFormat;			// Holds The Results After Searching For A Match
	WNDCLASS	wc;						// Windows Class Structure
	DWORD		dwExStyle;				// Window Extended Style
	DWORD		dwStyle;				// Window Style
	RECT		WindowRect;				// Grabs Rectangle Upper Left / Lower Right Values
	WindowRect.left = (long)0;			// Set Left Value To 0
	WindowRect.right = (long)width;		// Set Right Value To Requested Width
	WindowRect.top = (long)0;				// Set Top Value To 0
	WindowRect.bottom = (long)height;		// Set Bottom Value To Requested Height

	fullscreen = fullscreenflag;			// Set The Global Fullscreen Flag

	hInstance = GetModuleHandle(NULL);				// Grab An Instance For Our Window
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;	// Redraw On Size, And Own DC For Window.
	wc.lpfnWndProc = (WNDPROC)WndProc;					// WndProc Handles Messages
	wc.cbClsExtra = 0;									// No Extra Window Data
	wc.cbWndExtra = 0;									// No Extra Window Data
	wc.hInstance = hInstance;							// Set The Instance
	wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);			// Load The Default Icon
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);			// Load The Arrow Pointer
	wc.hbrBackground = NULL;									// No Background Required For GL
	wc.lpszMenuName = NULL;									// We Don't Want A Menu
	wc.lpszClassName = "OpenGL";								// Set The Class Name

	if (!RegisterClass(&wc))									// Attempt To Register The Window Class
	{
		MessageBox(NULL, "Failed To Register The Window Class.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;											// Return FALSE
	}

	if (fullscreen)												// Attempt Fullscreen Mode?
	{
		DEVMODE dmScreenSettings;								// Device Mode
		memset(&dmScreenSettings, 0, sizeof(dmScreenSettings));	// Makes Sure Memory's Cleared
		dmScreenSettings.dmSize = sizeof(dmScreenSettings);		// Size Of The Devmode Structure
		dmScreenSettings.dmPelsWidth = width;				// Selected Screen Width
		dmScreenSettings.dmPelsHeight = height;				// Selected Screen Height
		dmScreenSettings.dmBitsPerPel = bits;					// Selected Bits Per Pixel
		dmScreenSettings.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;

		if (ChangeDisplaySettings(&dmScreenSettings, CDS_FULLSCREEN) != DISP_CHANGE_SUCCESSFUL)
		{
			if (MessageBox(NULL, "The Requested Fullscreen Mode Is Not Supported By\nYour Video Card. Use Windowed Mode Instead?", "GL template", MB_YESNO | MB_ICONEXCLAMATION) == IDYES)
			{
				fullscreen = FALSE;		// Windowed Mode Selected.  Fullscreen = FALSE
			}
			else
			{
				MessageBox(NULL, "Program Will Now Close.", "ERROR", MB_OK | MB_ICONSTOP);
				return FALSE;									// Return FALSE
			}
		}
	}

	if (fullscreen)												// Are We Still In Fullscreen Mode?
	{
		dwExStyle = WS_EX_APPWINDOW;								// Window Extended Style
		dwStyle = WS_POPUP;										// Windows Style
		SetGameCursorVisible(false);									// Hide Mouse Pointer
	}
	else
	{
		dwExStyle = WS_EX_APPWINDOW | WS_EX_WINDOWEDGE;			// Window Extended Style
		dwStyle = WS_OVERLAPPEDWINDOW;							// Windows Style
		SetGameCursorVisible(false);
	}

	AdjustWindowRectEx(&WindowRect, dwStyle, FALSE, dwExStyle);		// Adjust Window To True Requested Size

	if (!(hWnd = CreateWindowEx(dwExStyle,							// Extended Style For The Window
		"OpenGL",							// Class Name
		title,								// Window Title
		dwStyle |							// Defined Window Style
		WS_CLIPSIBLINGS |					// Required Window Style
		WS_CLIPCHILDREN,					// Required Window Style
		0, 0,								// Window Position
		WindowRect.right - WindowRect.left,	// Calculate Window Width
		WindowRect.bottom - WindowRect.top,	// Calculate Window Height
		NULL,								// No Parent Window
		NULL,								// No Menu
		hInstance,							// Instance
		NULL)))								// Dont Pass Anything To WM_CREATE
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Window Creation Error.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	static	PIXELFORMATDESCRIPTOR pfd =				// pfd Tells Windows How We Want Things To Be
	{
		sizeof(PIXELFORMATDESCRIPTOR),				// Size Of This Pixel Format Descriptor
		1,											// Version Number
		PFD_DRAW_TO_WINDOW |						// Format Must Support Window
		PFD_SUPPORT_OPENGL |						// Format Must Support OpenGL
		PFD_DOUBLEBUFFER,							// Must Support Double Buffering
		PFD_TYPE_RGBA,								// Request An RGBA Format
		bits,										// Select Our Color Depth
		0, 0, 0, 0, 0, 0,							// Color Bits Ignored
		0,											// No Alpha Buffer
		0,											// Shift Bit Ignored
		0,											// No Accumulation Buffer
		0, 0, 0, 0,									// Accumulation Bits Ignored
		16,											// 16Bit Z-Buffer (Depth Buffer)  
		0,											// No Stencil Buffer
		0,											// No Auxiliary Buffer
		PFD_MAIN_PLANE,								// Main Drawing Layer
		0,											// Reserved
		0, 0, 0										// Layer Masks Ignored
	};

	if (!(hDC = GetDC(hWnd)))							// Did We Get A Device Context?
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Can't Create A GL Device Context.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	if (!(PixelFormat = ChoosePixelFormat(hDC, &pfd)))	// Did Windows Find A Matching Pixel Format?
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Can't Find A Suitable PixelFormat.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	if (!SetPixelFormat(hDC, PixelFormat, &pfd))		// Are We Able To Set The Pixel Format?
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Can't Set The PixelFormat.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	if (!(hRC = wglCreateContext(hDC)))				// Are We Able To Get A Rendering Context?
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Can't Create A GL Rendering Context.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	if (!wglMakeCurrent(hDC, hRC))					// Try To Activate The Rendering Context
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Can't Activate The GL Rendering Context.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	ShowWindow(hWnd, SW_SHOW);						// Show The Window
	SetForegroundWindow(hWnd);						// Slightly Higher Priority
	SetFocus(hWnd);									// Sets Keyboard Focus To The Window
	RegisterRawMouse(hWnd);
	ReSizeGLScene(width, height);					// Set Up Our Perspective GL Screen

	if (!InitGL())									// Initialize Our Newly Created GL Window
	{
		KillGLWindow();								// Reset The Display
		MessageBox(NULL, "Initialization Failed.", "ERROR", MB_OK | MB_ICONEXCLAMATION);
		return FALSE;								// Return FALSE
	}

	return TRUE;									// Success
}

LRESULT CALLBACK WndProc(HWND	hWnd,			// Handle For This Window
	UINT	uMsg,			// Message For This Window
	WPARAM	wParam,			// Additional Message Information
	LPARAM	lParam)			// Additional Message Information
{
	switch (uMsg)									// Check For Windows Messages
	{
	case WM_ACTIVATE:							// Watch For Window Activate Message
	{
		if (!HIWORD(wParam))					// Check Minimization State
		{
			active = TRUE;						// Program Is Active
		}
		else
		{
			active = FALSE;						// Program Is No Longer Active
		}

		return 0;								// Return To The Message Loop
	}

	case WM_SYSCOMMAND:							// Intercept System Commands
	{
		switch (wParam)							// Check System Calls
		{
		case SC_SCREENSAVE:					// Screensaver Trying To Start?
		case SC_MONITORPOWER:				// Monitor Trying To Enter Powersave?
			return 0;							// Prevent From Happening
		}
		break;									// Exit
	}

	case WM_CLOSE:								// Did We Receive A Close Message?
	{
		PostQuitMessage(0);						// Send A Quit Message
		return 0;								// Jump Back
	}

	case WM_KEYDOWN:							// Is A Key Being Held Down?
	{
		keys[wParam] = TRUE;					// If So, Mark It As TRUE
		return 0;								// Jump Back
	}

	case WM_KEYUP:								// Has A Key Been Released?
	{
		keys[wParam] = FALSE;					// If So, Mark It As FALSE
		return 0;								// Jump Back
	}
	case WM_INPUT:
	{
		UINT size = sizeof(RAWINPUT);
		RAWINPUT input;
		if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &input, &size,
			sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
			input.header.dwType == RIM_TYPEMOUSE && active)
		{
			const RAWMOUSE& mouse = input.data.mouse;
			if ((mouse.usFlags & MOUSE_MOVE_ABSOLUTE) == 0)
			{
				// Read relative deltas directly. The Windows cursor is never moved.
				camera.Rotate((float)-mouse.lLastX * 0.08f,
					(float)-mouse.lLastY * 0.08f);
			}
		}
		return 0;
	}

	case WM_SIZE:								// Resize The OpenGL Window
	{
		ReSizeGLScene(LOWORD(lParam), HIWORD(lParam));  // LoWord=Width, HiWord=Height
		return 0;								// Jump Back
	}
	}

	// Pass All Unhandled Messages To DefWindowProc
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE	hInstance,			// Instance
	HINSTANCE	hPrevInstance,		// Previous Instance
	LPSTR		lpCmdLine,			// Command Line Parameters
	int			nCmdShow)			// Window Show State
{
	MSG		msg;									// Windows Message Structure
	BOOL	done = FALSE;								// Bool Variable To Exit Loop

	fullscreen = TRUE;							// Fullscreen Mode

	const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	const int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// Create Our OpenGL Window at the actual screen resolution.
	if (!CreateGLWindow((char*)"Underwater World", screenWidth, screenHeight, 32, fullscreen))
	{
		return 0;									// Quit If Window Was Not Created
	}

	while (!done)									// Loop That Runs While done=FALSE
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))	// Is There A Message Waiting?
		{
			if (msg.message == WM_QUIT)				// Have We Received A Quit Message?
			{
				done = TRUE;							// If So done=TRUE
			}
			else									// If Not, Deal With Window Messages
			{
				TranslateMessage(&msg);				// Translate The Message
				DispatchMessage(&msg);				// Dispatch The Message
			}
		}
		else										// If There Are No Messages
		{
			if (active)								// Program Active?
			{
				if (keys[VK_ESCAPE])				// Was ESC Pressed?
				{
					done = TRUE;						// ESC Signalled A Quit
				}
				else								// Not Time To Quit, Update Screen
				{
					DrawGLScene();					// Draw The Scene
					SwapBuffers(hDC);				// Swap Buffers (Double Buffering)
				}
			}

			if (keys[VK_F1])						// Is F1 Being Pressed?
			{
				keys[VK_F1] = FALSE;					// If So Make Key FALSE
				KillGLWindow();						// Kill Our Current Window
				fullscreen = !fullscreen;				// Toggle Fullscreen / Windowed Mode
				const int newWidth = fullscreen ? GetSystemMetrics(SM_CXSCREEN) : 640;
				const int newHeight = fullscreen ? GetSystemMetrics(SM_CYSCREEN) : 480;
				if (!CreateGLWindow((char*)"Underwater World", newWidth, newHeight, 32, fullscreen))
				{
					return 0;						// Quit If Window Was Not Created
				}
			}
		}
	}

	// Shutdown
	KillGLWindow();									// Kill The Window
	return (msg.wParam);							// Exit The Program
}