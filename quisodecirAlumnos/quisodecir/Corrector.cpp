

#include "stdafx.h"
#include "corrector.h"
#include <cstdio>
#include <cstring>
#include <cctype>

// ===============================================================
// FUNCIONES AUXILIARES
// ===============================================================

// Limpia una palabra eliminando signos y convirtiéndola a minúsculas
void LimpiarPalabra(const char* in, char* out)
{
    int i = 0;
    for (int k = 0; in[k] != '\0' && i < TAMTOKEN - 1; k++)
    {
        unsigned char ch = (unsigned char)in[k];

        // Eliminar signos de puntuación más comunes
        if (ch == '.' || ch == ',' || ch == ';' || ch == ':' ||
            ch == '(' || ch == ')' || ch == '"' || ch == '\'' ||
            ch == '?' || ch == '!' || ch == '[' || ch == ']' ||
            ch == '{' || ch == '}')
        {
            continue;
        }

        out[i++] = (char)tolower(ch);
    }
    out[i] = '\0';
}

// Ordenamiento simple (insertion sort) paralelo para palabras y estadísticas
void OrdenarDiccionario(char palabras[][TAMTOKEN], int stats[], int n)
{
    int i, j;
    char key[TAMTOKEN];
    int skey;

    for (i = 1; i < n; i++)
    {
        strcpy(key, palabras[i]);
        skey = stats[i];

        j = i - 1;
        while (j >= 0 && strcmp(palabras[j], key) > 0)
        {
            strcpy(palabras[j + 1], palabras[j]);
            stats[j + 1] = stats[j];
            j--;
        }

        strcpy(palabras[j + 1], key);
        stats[j + 1] = skey;
    }
}

// Búsqueda binaria en diccionario ordenado
int BuscarEnDiccionario(char palabras[][TAMTOKEN], int n, const char* key)
{
    int L = 0;
    int R = n - 1;

    while (L <= R)
    {
        int mid = (L + R) / 2;
        int cmp = strcmp(palabras[mid], key);

        if (cmp == 0)
            return mid;

        if (cmp < 0)
            L = mid + 1;
        else
            R = mid - 1;
    }

    return -1;
}

// Elimina duplicados consecutivos de un arreglo ordenado
int EliminarDuplicados(char arr[][TAMTOKEN], int n)
{
    if (n <= 1) return n;

    int i, j = 0;

    for (i = 1; i < n; i++)
    {
        if (strcmp(arr[j], arr[i]) != 0)
        {
            j++;
            strcpy(arr[j], arr[i]);
        }
    }

    return j + 1;
}

// ===============================================================
// IMPLEMENTACIÓN DE LAS FUNCIONES DEL PDF
// ===============================================================


void Diccionario(
    char* szNombre,
    char szPalabras[][TAMTOKEN],
    int iEstadisticas[],
    int& iNumElementos)
{
    iNumElementos = 0;

    if (!szNombre) return;

    FILE* f = fopen(szNombre, "r");
    if (!f) return;

    char buffer[256], limpia[TAMTOKEN];

    while (fscanf(f, "%255s", buffer) == 1)
    {
        LimpiarPalabra(buffer, limpia);
        if (limpia[0] == '\0') continue;

        // Buscar si ya existe
        int found = -1;
        for (int i = 0; i < iNumElementos; i++)
        {
            if (strcmp(szPalabras[i], limpia) == 0)
            {
                found = i;
                break;
            }
        }

        if (found != -1)
        {
            iEstadisticas[found]++;
        }
        else
        {
            if (iNumElementos < NUMPALABRAS)
            {
                strcpy(szPalabras[iNumElementos], limpia);
                iEstadisticas[iNumElementos] = 1;
                iNumElementos++;
            }
        }
    }

    fclose(f);

    // Ordenar todo alfabéticamente
    OrdenarDiccionario(szPalabras, iEstadisticas, iNumElementos);
}



void ClonaPalabras(
    char* szPalabraLeida,
    char szPalabrasSugeridas[][TAMTOKEN],
    int& iNumSugeridas)
{
    iNumSugeridas = 0;

    if (!szPalabraLeida) return;

    const char alfabeto[] =
        "abcdefghijklmnopqrstuvwxyz";

    int L = strlen(szPalabraLeida);

    // 1) Palabra original
    strcpy(szPalabrasSugeridas[iNumSugeridas++], szPalabraLeida);

    // 2) Eliminaciones
    for (int i = 0; i < L; i++)
    {
        char tmp[TAMTOKEN];
        int p = 0;
        for (int j = 0; j < L; j++)
        {
            if (j == i) continue;
            tmp[p++] = szPalabraLeida[j];
        }
        tmp[p] = '\0';

        if (p > 0)
            strcpy(szPalabrasSugeridas[iNumSugeridas++], tmp);
    }

    // 3) Transposiciones
    for (int i = 0; i < L - 1; i++)
    {
        char tmp[TAMTOKEN];
        strcpy(tmp, szPalabraLeida);

        char c = tmp[i];
        tmp[i] = tmp[i + 1];
        tmp[i + 1] = c;

        strcpy(szPalabrasSugeridas[iNumSugeridas++], tmp);
    }

    // 4) Sustituciones
    for (int i = 0; i < L; i++)
    {
        for (int a = 0; alfabeto[a] != '\0'; a++)
        {
            char tmp[TAMTOKEN];
            strcpy(tmp, szPalabraLeida);
            tmp[i] = alfabeto[a];

            strcpy(szPalabrasSugeridas[iNumSugeridas++], tmp);
        }
    }

    // 5) Inserciones
    for (int pos = 0; pos <= L; pos++)
    {
        for (int a = 0; alfabeto[a] != '\0'; a++)
        {
            char tmp[TAMTOKEN];
            int p = 0;

            // antes de pos
            for (int j = 0; j < pos; j++)
                tmp[p++] = szPalabraLeida[j];

            // nueva letra
            tmp[p++] = alfabeto[a];

            // después de pos
            for (int j = pos; j < L; j++)
                tmp[p++] = szPalabraLeida[j];

            tmp[p] = '\0';

            strcpy(szPalabrasSugeridas[iNumSugeridas++], tmp);
        }
    }

    // Ordenar y quitar duplicados
    // Orden ascendente
    for (int i = 1; i < iNumSugeridas; i++)
    {
        char key[TAMTOKEN];
        strcpy(key, szPalabrasSugeridas[i]);

        int j = i - 1;
        while (j >= 0 && strcmp(szPalabrasSugeridas[j], key) > 0)
        {
            strcpy(szPalabrasSugeridas[j + 1], szPalabrasSugeridas[j]);
            j--;
        }
        strcpy(szPalabrasSugeridas[j + 1], key);
    }

    iNumSugeridas = EliminarDuplicados(szPalabrasSugeridas, iNumSugeridas);
}



void ListaCandidatas(
    char szPalabrasSugeridas[][TAMTOKEN],
    int iNumSugeridas,
    char szPalabras[][TAMTOKEN],
    int iEstadisticas[],
    int iNumElementos,
    char szListaFinal[][TAMTOKEN],
    int iPeso[],
    int& iNumLista)
{
    iNumLista = 0;

    for (int i = 0; i < iNumSugeridas; i++)
    {
        int idx = BuscarEnDiccionario(szPalabras, iNumElementos,
            szPalabrasSugeridas[i]);

        if (idx >= 0)
        {
            strcpy(szListaFinal[iNumLista], szPalabras[idx]);
            iPeso[iNumLista] = iEstadisticas[idx];
            iNumLista++;
        }
    }

    // Ordenar por peso DESC y luego por alfabético
    int i, j;

    for (i = 0; i < iNumLista - 1; i++)
    {
        int best = i;
        for (j = i + 1; j < iNumLista; j++)
        {
            if (iPeso[j] > iPeso[best])
                best = j;
            else if (iPeso[j] == iPeso[best])
            {
                if (strcmp(szListaFinal[j], szListaFinal[best]) < 0)
                    best = j;
            }
        }

        if (best != i)
        {
            char tmp[TAMTOKEN];
            strcpy(tmp, szListaFinal[i]);
            strcpy(szListaFinal[i], szListaFinal[best]);
            strcpy(szListaFinal[best], tmp);

            int t = iPeso[i];
            iPeso[i] = iPeso[best];
            iPeso[best] = t;
        }
    }
}