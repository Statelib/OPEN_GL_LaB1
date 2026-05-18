#include <GL/freeglut.h>
float angle = 01.0f; // Угол поворота сферы

void InitRendering() {
	
	glEnable(GL_DEPTH_TEST); // функция, для реализации дальних линий, чтобы не создавался эффект накладывания дальних на ближний
}

void Display() { 
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // функция очистки предыдущего кадра и z-буфера(память, которая держит состояния пикселей, какие ближе, а какие удалены по расстоянию)

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); // сброс матрицы в начальное состояние

	glTranslatef(0.0f, 0.0f, -10.0f); // перемещение точки оси на по оси Z вглубь экрана

	glRotatef(angle, 1.0f, 1.0f, 0.0f); // вращение счены на угол, задают ось вращения 

	glColor3f(0.0f, 1.0f, 0.0f); // установка цвета RGB

	glutWireSphere(1.0f, 30, 30); // отрисовка сферы, состоящую из линий 
	
	glutSwapBuffers(); // смена мест скрытого и видимого буфера экрана
}

void reshape(int w, int h) {
  if (h == 0) 
  {
    h = 1;
  }
  float aspect = (float)w / (float)h; // вычисление соотношения ширины и высоты
  
  glViewport(0, 0, w, h); // положение фигуры относительно окна вывода

  glMatrixMode(GL_PROJECTION); // режим настройки камеры 
  glLoadIdentity(); // сброс старой матрицы 

  gluPerspective(45.0, aspect, 1.0, 10.0);

}
void timer(int value) {
	angle += 0.5f;
	if (angle > 360.0f) { // реализация бесконечного вращения, с помощью сброса угла
        angle -= 360.0f;

	}
    glutPostRedisplay(); // передача данных функции display
    glutTimerFunc(16, timer, 0); // вызов функци раз в 16 мс

}

int main(int argc, char** argv) {
	glutInit(&argc,argv); // инициализация библиотеки 
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH); // включение двойной буфферизации ( исключает мерцание экрана), включение поддержки RGB режима, выделение память под z-буфер 
	glutInitWindowSize(1200,980); // создание разрешение окна
	glutCreateWindow("OpenGL_Lab1_Shirshov DE, 4431");
	
	InitRendering();

	glutDisplayFunc(Display); // вызов функции display, когда необходимо нарисовать или обновить изображение
	glutReshapeFunc(reshape); // вызов reshape, при изменении окна и при открытии консольного приложения
	glutTimerFunc(0,timer,0); // вызов бесконечной анимации 

	glutMainLoop(); // бесконечный цикл 


	return 0;
}

