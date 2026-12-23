from subprocess import check_output
names=dict(KERNEL32='ExitProcess Sleep GetModuleHandleA GetProcAddress GetModuleFileNameW SetCurrentDirectoryW QueryPerformanceCounter QueryPerformanceFrequency MoveFileExA',USER32='SetWindowLongPtrA SetWindowPos MessageBoxA ShowWindow PeekMessageA TranslateMessage GetSystemMetrics GetCursorPos SetCursorPos ClientToScreen GetClientRect SetProcessDPIAware AdjustWindowRect DefWindowProcA DispatchMessageA RegisterClassExA CreateWindowExA GetDC GetForegroundWindow SetCursor',GDI32='ChoosePixelFormat SetPixelFormat SwapBuffers',OPENGL32='wglCreateContext wglGetProcAddress wglMakeCurrent',OLE32='CoInitializeEx CoCreateInstance CoUninitialize',WINMM='PlaySoundA',msvcrt='fopen fclose fread fwrite sprintf memcpy memset sin cos sincos tan exp sqrt floor atan2')
allnames={n:k for k,vs in names.items() for n in vs.split()}
with open('imports.def','w') as f:
 print('IMPORTS',file=f)
 for line in check_output(['nm','-u','game.o']).decode().splitlines():
  sym=line.split()[-1]
  if sym=='sincos':raise ValueError('No sincos in Windows CRT')
  print(' '+allnames[sym]+'.'+sym,file=f)
