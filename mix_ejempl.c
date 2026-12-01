#include <stdio.h>
#include <pthread.h>

typedef struct s_data
{
	int	contador;
	pthread_mutex_t mutex;
} t_data;

void *suma(void *arg)
{
	t_data	*data;
	int i;

	i = 0;
	data = (t_data *)arg;
	while(i < 7)
	{
		pthread_mutex_lock(&data->mutex);
		data->contador++;
		pthread_mutex_unlock(&data->mutex);
		i++;
	}
	return(NULL);
}

int main(void)
{
	pthread_t hilo1;
	pthread_t hilo2;
	pthread_t hilo3;
	int error;

	t_data	data;

	data.contador = 0;

	if(pthread_mutex_init(&data.mutex, NULL) != 0)
		return(1);
	if(pthread_create(&hilo1, NULL, suma, &data) != 0)
	{
		pthread_mutex_destroy(&data.mutex);
		return(1);
	}
	if(pthread_create(&hilo2, NULL, suma, &data) != 0)
	{
		pthread_join(hilo1, NULL);
		pthread_mutex_destroy(&data.mutex);
		return(1);
	}
	if(pthread_create(&hilo3, NULL, suma, &data)!= 0)
	{
		pthread_join(hilo1, NULL);
		pthread_join(hilo2, NULL);
		pthread_mutex_destroy(&data.mutex);
		return(1);
	
	}

	error = 0;
	if(pthread_join(hilo1, NULL) != 0)
		error = 1;
	if(pthread_join(hilo2, NULL) != 0)
		error = 1;
	if(pthread_join(hilo3, NULL) != 0)
		error = 1;
	if(error == 0)
		printf("contador: %d\n", data.contador);
	if(pthread_mutex_destroy(&data.mutex) != 0)
		error = 1;
	

	return(error);
}






#include <pthread.h>
#include <stdio.h>

typedef struct s_pedido
{
    int             listo;
    pthread_mutex_t mutex;
    pthread_cond_t  cond;
}   t_pedido;

void *enviar_pedido(void *arg)
{
    t_pedido *pedido;

    pedido = (t_pedido *)arg;
    pthread_mutex_lock(&pedido->mutex);

    while (pedido->listo == 0)
        pthread_cond_wait(&pedido->cond, &pedido->mutex);

    printf("Pedido enviado\n");

    pthread_mutex_unlock(&pedido->mutex);
    return (NULL);
}

int main(void)
{
    t_pedido    pedido;
    pthread_t   hilo;

    pedido.listo = 0;
    if (pthread_mutex_init(&pedido.mutex, NULL) != 0)
        return (1);
    if (pthread_cond_init(&pedido.cond, NULL) != 0)
    {
        pthread_mutex_destroy(&pedido.mutex);
        return (1);
    }
    if (pthread_create(&hilo, NULL, enviar_pedido, &pedido) != 0)
    {
        pthread_cond_destroy(&pedido.cond);
        pthread_mutex_destroy(&pedido.mutex);
        return (1);
    }

    pthread_mutex_lock(&pedido.mutex);
    pedido.listo = 1;
    printf("Pedido preparado\n");
    pthread_cond_broadcast(&pedido.cond);
    pthread_mutex_unlock(&pedido.mutex);

    pthread_join(hilo, NULL);
    pthread_cond_destroy(&pedido.cond);
    pthread_mutex_destroy(&pedido.mutex);
    return (0);
}
