#include "../include/arbol.h"
#include "../include/ferreteria.h"
#include "../include/utilitarias.h"
#include "../include/cola_dinamica.h"

int procesar_pedidos(const char * path_prods, const char * path_pedidos, const char * path_indice)
{
    FILE* pfPedidos;
    FILE* pfProductos;
    FILE* pfFaltantes;
    FILE* pfRealizados;
    tCola colaPedidos;
    tArbolBinBusq arbolIndice;
    t_pedido pedido,
             pedidoSacado;
    t_producto_stock producto;
    t_reg_ind registroIndice;
    unsigned codPedidoActual;
    unsigned tieneFaltantes; //1 SI, 0 NO
    float total, totalProd;
    int retLeerPedidos; //VALOR QUE RETORNA LEER PEDIDOS

    pfPedidos = fopen(path_pedidos,"rt");
    if(!pfPedidos)
        return 0; //ERROR AL ABRIR ARCHIVO DE PEDIDOS

    pfProductos = fopen(path_prods,"r+b");
    if(!pfProductos)
    {
        fclose(pfPedidos);
        return 0; //ERROR AL ABRIR ARCHIVO DE PRODUCTOS
    }

    pfRealizados = fopen("../Archivos/mis_pedidos_realizados.txt","wt");
    if(!pfRealizados)
    {
        fclose(pfPedidos);
        fclose(pfProductos);
        return 0; //ERROR AL CREAR EL ARCHIVO DE PEDIDOS REALIZADOS
    }

    pfFaltantes = fopen("../Archivos/mis_pedidos_faltantes.txt","wt");
    if(!pfFaltantes)
    {
        fclose(pfPedidos);
        fclose(pfProductos);
        fclose(pfRealizados);
        return 0; //ERROR AL CREAR EL ARCHIVO DE PEDIDOS REALIZADOS
    }

    crearArbolBinBusq_res(&arbolIndice);
    crear_cola_res(&colaPedidos);

    cargarArchivoBinOrdenadoArbolBinBusq_res(&arbolIndice,path_indice,sizeof(t_reg_ind));

    //mostrar_indice_productos_res(path_indice);
    //recorrerEnOrdenSimpleArbolBinBusq_res(&arbolIndice,NULL,printIndice);

    retLeerPedidos = leer_pedido_res(&pedido,pfPedidos);
    while(retLeerPedidos)
    {
        //printPedido(&pedido);
        codPedidoActual = pedido.cod_ped;
        tieneFaltantes = 0;
        while(retLeerPedidos && pedido.cod_ped == codPedidoActual)
        {
            strcpy(registroIndice.cod_prod,pedido.cod_prod);
            //buscarElemArbolBinBusq_res(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
            buscarElemArbolBinBusq(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
            fseek(pfProductos,(registroIndice.nro_reg - 1)*sizeof(t_producto_stock),SEEK_SET);
            fread(&producto,sizeof(t_producto_stock),1,pfProductos);
            //printProducto(&producto);
            if(producto.stock < pedido.cant)
                tieneFaltantes = 1;
            //poner_en_cola_res(&colaPedidos,&pedido,sizeof(t_pedido));
            poner_en_cola(&colaPedidos,&pedido,sizeof(t_pedido));
            retLeerPedidos = leer_pedido_res(&pedido,pfPedidos);
        }
        if(tieneFaltantes)
        {
            fprintf(pfFaltantes,"Pedido %d con faltantes:\n",codPedidoActual);
            //while(sacar_de_cola_res(&colaPedidos,&pedidoSacado,sizeof(t_pedido)))
            while(sacar_de_cola(&colaPedidos,&pedidoSacado,sizeof(t_pedido)))
            {
                strcpy(registroIndice.cod_prod,pedidoSacado.cod_prod);
                //buscarElemArbolBinBusq_res(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
                buscarElemArbolBinBusq(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
                fseek(pfProductos,(registroIndice.nro_reg - 1)*sizeof(t_producto_stock),SEEK_SET);
                fread(&producto,sizeof(t_producto_stock),1,pfProductos);
                if(producto.stock < pedidoSacado.cant)
                    fprintf(pfFaltantes," -%11s-%-20s:%7u%7u F\n",producto.cod,producto.descripcion,producto.stock,pedidoSacado.cant);
                else
                    fprintf(pfFaltantes," -%11s-%-20s:%7u%7u\n",producto.cod,producto.descripcion,producto.stock,pedidoSacado.cant);
            }
            fprintf(pfFaltantes,"\n");
        }
        else
        {
            fprintf(pfRealizados,"Pedido %d procesado:\n",codPedidoActual);
            total = 0;
            //while(sacar_de_cola_res(&colaPedidos,&pedidoSacado,sizeof(t_pedido)))
            while(sacar_de_cola(&colaPedidos,&pedidoSacado,sizeof(t_pedido)))
            {
                strcpy(registroIndice.cod_prod,pedidoSacado.cod_prod);
                //buscarElemArbolBinBusq_res(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
                buscarElemArbolBinBusq(&arbolIndice,&registroIndice,sizeof(t_reg_ind),cmp_ind_cod_prod_res);
                fseek(pfProductos,(registroIndice.nro_reg - 1)*sizeof(t_producto_stock),SEEK_SET);
                fread(&producto,sizeof(t_producto_stock),1,pfProductos);
                total += producto.precio * pedidoSacado.cant;
                totalProd = producto.precio * pedidoSacado.cant;
                fprintf(pfRealizados,"-%11s-%-20s:%7u%7u $ %.2f $ %.2f\n",producto.cod,producto.descripcion,producto.stock,pedidoSacado.cant,producto.precio,totalProd);
                //ACTUALIZO EL STOCK
                producto.stock -= pedidoSacado.cant;
                fseek(pfProductos,(registroIndice.nro_reg - 1)*sizeof(t_producto_stock),SEEK_SET);
                fwrite(&producto,sizeof(t_producto_stock),1,pfProductos);
            }
            fprintf(pfRealizados,"TOTAL: $ %.2f\n\n",total);
        }
    }
    fclose(pfPedidos);
    fclose(pfProductos);
    fclose(pfRealizados);
    fclose(pfFaltantes);
    vaciarArbolBin_res(&arbolIndice);

    return 1;
}
