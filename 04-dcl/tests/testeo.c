int a;
algo (b)();
algo c[]();
akjds (d);
double (*e()[])(); //hola como estas
hola ca()[];
ka hola;
jijo (((*(a))[]))(); /*como vaaa*/
int *****coso()();
float z[10][20][1];
char hola[10];
char _234567812345678123456781234567812345678123456781234567812345678; //variable con 64 caracteres
double asd()();
long _234567812345678123456781234567812345678123456781234567812345678asdasdaaa;
// ===============================
//  Casos simples
// ===============================
int a;
char b;
float c;
double d;
void v;

// ===============================
//  Funciones sin parámetros
// ===============================
int f();
char g();
double h();
void k();
float *pfunc();
int (**qfunc())();
double *(*rfunc())[];

// ===============================
//  Arrays
// ===============================
int arr1[10];
char arr2[3][4];
double arr3[2][3][4];

// Arrays de funciones (válido en K&R dcl, aunque en C real no)
int farr()[10];
char (*farr2())[];
double (*farr3())[20];

// ===============================
// Punteros
// ===============================
int *p1;
char **p2;
float ***p3;
double ******p4;
void *pv;

// ===============================
// Combinaciones estilo K&R (válidas)
// ===============================
int (*(*x)())();
char *(*(*y[5])())[];
float (**(*z())())[3];

// ===============================
// Cosas desagradables pero válidas en el ejercicio
// ===============================
long *****m();
unsigned **(*t())[];
short (*(*u[3][4])())[];
double (*e()[])();

// ===============================
// Identificadores largos (para romper cosas)
// ===============================
char _234567812345678123456781234567812345678123456781234567812345678;
long _234567812345678123456781234567812345678123456781234567812345678asdasdaaa;

// ===============================
// Casos inválidos (para que detectes error)
// ===============================
algo (b)();          // "algo" no es un tipo
algo c[]();          // idem
akjds (d);           // idem
hola ca()[];         // idem
ka hola;             // idem

// ===============================
// Combinaciones profundas
// ===============================
jijo (((*(a))[]))();  /* no es tipo → debe fallar */
double (*E()[])();    // válido: función sin parámetros que devuelve puntero a array

// ===============================
// Más arrays y funciones sin parámetros
// ===============================
float z[10][20][1];
char holaArr[10];

// ===============================
// Declaraciones finales válidas
// ===============================
double asd()();
int *****coso()();

// Fin del archivo

