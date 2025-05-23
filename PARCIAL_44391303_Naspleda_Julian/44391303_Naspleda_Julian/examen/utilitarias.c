#include "../include/utilitarias.h"
#include "../include/ferreteria.h"

void printIndice(void* info, unsigned n,void* params)
{
    t_reg_ind* pRegInd = (t_reg_ind*) info;
    printf("%s|%u\n",pRegInd->cod_prod,pRegInd->nro_reg);
}

void printPedido(void* info)
{
    t_pedido* pedido = (t_pedido*)info;
    printf("%u|%s|%u\n",pedido->cod_ped,pedido->cod_prod, pedido->cant);
}

void printProducto(void* info)
{
    t_producto_stock* producto = (t_producto_stock*)info;
    printf("%s|%s|%u|%.2f\n",producto->cod,producto->descripcion,producto->stock,producto->precio);
}
