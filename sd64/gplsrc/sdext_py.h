/* SDEXT_PY.H
 * SD definitions for python.
 * Copyright (c)2026 The SD Developers, All Rights Reserved
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software Foundation,
 * Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 * 
 * START-HISTORY:
 * 
 * rev 1.0-3 mab only define _XOPEN_SOURCE if not previously defined
 *           add MAX_MESSAGE_SIZE used in messages.c to limit message size read from MESSAGES file
 * 31 Dec 23 SD launch - prior history suppressed
 * 02 Jul 24 mab define max string size.
 * 06 Aug 24 mab define sdext max arg 
 * END-HISTORY
 *
 * START-DESCRIPTION:
 *
 * END-DESCRIPTION
 *
 * START-CODE
 */
#ifndef __SDPYD
#define __SDPYD
/*  PYTHON FUNCTIONS  */

#ifdef EMBED_PYTHON
#include "sdext_python_inc.h"  /* NOTE! this file is created by the install script !!! */

/* sdext_py.c         */
void sdext_py(int key, char* Arg, char* Arg2, char* Arg3, char* Arg4, char* Arg5, char* Arg6, char* Arg7);
int sdext_py_finalize(void);
int sd_py_call_function(const char *function_name, const char *result_name, const char *Arg1, const char *Arg2, const char *Arg3, const char *Arg4,const char *Arg5);
int sd_py_call_functionS(const char *function_name, const char *Arg1, const char *Arg2, const char *Arg3, const char *Arg4,const char *Arg5);

/* sdext_py_schdlr.c   */
#define SD_EVENT_NAME_SIZE 64
#define SD_EVENT_PAYLOAD_SIZE 4096
#define SD_EVENT_QUEUE_LIMIT 1024

typedef struct SD_EVENT {
  char name[SD_EVENT_NAME_SIZE];
  char payload[SD_EVENT_PAYLOAD_SIZE];
  struct SD_EVENT *next;
} SD_EVENT;

/* sdext_pyobj.c      */

int PyDictCrte(char* dictname);
int PyDictClr(char* dictname );
int PyDictValSetS(char* dictname, char* key, char* value);
int PyDictValGetS(char* dictname, char* key);
int PyDictDel(char* dictname, char* key);
int PyDictKeysS(char* dictname);
int PyDictValuesS(char* dictname);

int PyListGet(char* listname);
int PyListAppd(char* listname, char* objname);
int PyListClr(char* listname);

int PyStrSet(char* strname, char* strvalue );
int PyStrGet(char* strname );

int PyObjLen(char* objname);
int PyObjType(char* objname);

int PyDelObj(char* objname);

int sd_py_add_multi_value_to_list(PyObject *list, const char *value_list);
void obj_to_str(PyObject* pval);
PyObject* lookup_dict_item(PyObject* dict, const char* key);
PyObject* List_To_String(PyObject* list, int sep_char);

    
/* sdext_pygui.c        */

/* pre define the Gui Module we will use, provide function to set this by user*/
# define PyGuiModuleSz 20
extern char PyGuiModule[PyGuiModuleSz];
extern PyObject *global_dict, *main_module;  /* global PyObjects that must hang around between calls */
//
int sdext_SD_PyInit();
int sdext_SD_PyFinal();
int sdext_SD_IsPyInit();
int sdext_SD_PyRunStr(const char* Arg);
int sdext_SD_PyRunFile(const char* Arg);
int sdext_SD_PyGetAtt(const char* Arg);

int sdext_SD_PyGuiStep();
int sdext_SD_PyPoll();

int sdext_SD_PyGuiWinUpdate(const char *Arg, const char *Arg2, const char *Arg3);
int sdext_SD_PyGuiWinUpdateS(const char *Arg, const char *Arg2, const char *Arg3);
int sdext_SD_PyGuiWinUpdValues(const char *Arg, const char *Arg2, const char *Arg3);

int sdext_SD_PyGuiTableSet(const char *Arg, const char *Arg2);
int sdext_SD_PyGuiTableGet(const char *Arg);

int sdext_SD_PyCallFunction(const char *Arg, const char *Arg2, const char *Arg3, const char *Arg4, const char *Arg5, const char *Arg6, const char *Arg7);
int sdext_SD_PyCallFunctionS(const char *Arg, const char *Arg2, const char *Arg3, const char *Arg4, const char *Arg5, const char *Arg6);

int sd_py_update_key_value_in_window(const char *window_name, const char *key_name, const char *new_text);
int sd_py_update_multi_key_value_in_window(const char *window_name, const char *key_list, const char *value_list);
int sd_py_update_window_values_list(const char *window_name, const char *key_name, const char *listname); 
int sd_py_table_set(const char *list_name, const char *dyn_list);
void sd_py_table_get(const char *list_name);

    

#endif

#endif