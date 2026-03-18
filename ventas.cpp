#include <iostream>
using namespace std;
// VEAMOS EL CAMBIO XDDDDDDDDDDDDDDDDDDDD
// A ver otro cambio  gatos
struct vendedor
{
    int codigo;
    char nombre[50];
    char sucursal[50];
};

struct venta
{
    int CodVendedor;
    int CodProducto;
    float monto;
    int fecha;
};
bool ValidarCodigo( venta vendidos[], int pos)
{
    vendedor v;
    FILE *f = fopen("vendedores.dat", "rb");
    if (f != NULL)
    {
        while (fread(&v, sizeof(vendedor), 1, f) == 1)
        {
            if (vendidos[pos].CodVendedor == v.codigo)
            {
                cout << "El codigo de vendedor insertado si existe" << endl;
                fclose(f);
                return false;
            }
        }
        fclose(f);
        cout << "El codigo del vendedor no existe, vuelve a insertar" << endl;
    }
    else
    {
        cout << "No se pudo abrir el archivo" << endl;
    }
    return true;
}
void CargarVentas(int cant, venta vendidos[])
{
    for (int i = 0; i < cant; i++)
    {
        cout << "Ingrese la fecha en formato AAAAMMDD" << endl;
        cin >> vendidos[i].fecha;
        cout << "Ingrese el codigo del producto" << endl;
        cin >> vendidos[i].CodProducto;
        cout << "Ingrese el precio " << endl;
        cin >> vendidos[i].monto;
        do{
            cout << "Ingrese el codigo del vendedor" << endl;
            cin >>vendidos[i].CodVendedor;
        } while (ValidarCodigo(vendidos, i));
        cout << "Se cargo la venta correctamente" << endl;
    }
    return;
}
void GuardarEnArchivo(venta vendidos[], int cant)
{
    FILE *T=fopen("ventas_diarias.dat", "wb");
    if (T != NULL)
    { 
        fwrite(vendidos, sizeof(venta), cant, T);
        fclose(T);
        cout << "Los datos fueron guardados en el archivo correctamente"<< endl;
    }
    else
    {
        cout << "No se pudo crear el archivo" << endl;
    }
    return;
}
int main()
{
    venta vendidos[1000]; 
    int cant = 1000;
    CargarVentas(cant, vendidos);
    GuardarEnArchivo(vendidos, cant);
    return 0;
}
