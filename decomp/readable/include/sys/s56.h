/* S56: the file browser control (LibFileBrowser, sdk_lib.h): a list box of a directory's files and
 * subdirectories. Lib_FileBrowserSetPath lists dir (Lib_FileBrowserScanFiles, then Lib_FileBrowserScanDirs),
 * turns the name offsets into pointers and hands the list to the list box. Lib_FileBrowserOnEvent, the window
 * key handler Lib_FileBrowserCreate installs (Lib_WindowAddKeyHandler with the browser's id), follows the list
 * box's selection and opens a directory pressed twice (Lib_FileBrowserOpenSelected).
 * The directory search uses Fs_FindFirst / Fs_FindNext and the host close, or the Fs_Dir* calls when S32's
 * g_fsUseGdrom is set. */
#ifndef S56_H
#define S56_H

/* LibFileBrowser.flags (Lib_FileBrowserCreate's flags). */
#define LIB_FILEBROWSER_OPEN_OTHERS 0x01 /* an entry after the directories opens as a path */
#define LIB_FILEBROWSER_DIRS 0x02        /* list the subdirectories ("<name>") and open them */
#define LIB_FILEBROWSER_FILES 0x04       /* list the files matching patterns */
#define LIB_FILEBROWSER_SORT 0x10        /* sort each scan's entries (qsort, Lib_FileBrowserCompareNames) */
#define LIB_FILEBROWSER_MARK_DIRS 0x20   /* colour the directories holding a matching file */
#define LIB_FILEBROWSER_BASE_NAMES 0x40  /* list files by Path_GetBaseName */

/* Text colours (ARGB). */
#define LIB_FILEBROWSER_COLOR_210 0xff00ff00u
#define LIB_FILEBROWSER_FILE_COLOR 0xff000000u
#define LIB_FILEBROWSER_MARKED_DIR_COLOR 0xffffff57u

/* Initial LibGrowBuf sizes (Lib_FileBrowserCreate): names 0x1000 bytes, entries and colours 0x400 words. */
#define LIB_FILEBROWSER_NAMES_BYTES 0x1000
#define LIB_FILEBROWSER_ENTRY_SLOTS 0x400
#define LIB_GROWBUF_STEP 0x1000 /* Lib_FileBrowserAddEntry rounds a grown buffer up to 4 KB */

#define LIB_FIND_ATTR_DIR 0x10 /* FindData.attrib: a directory */
#define LIB_FIND_END (-1)      /* Fs_FindFirst / Fs_DirFindFirst: nothing found */
#define LIB_PATH_SEPARATOR '\\'

/* LibWindow.events bits the file browser reads or sets. */
#define LIB_WINDOW_EVENT_LIST_SELECT 0x100    /* a list box selection changed */
#define LIB_WINDOW_EVENT_LIST_PRESS 0x200     /* a list box entry was pressed */
#define LIB_WINDOW_EVENT_LIST_REFILLED 0x800  /* Lib_FileBrowserOpenSelected listed another directory */
#define LIB_WINDOW_EVENT_BROWSER_SELECT 0x1000 /* Lib_FileBrowserOnEvent: with LIST_SELECT */
#define LIB_WINDOW_EVENT_FILE_CHOSEN 0x2000   /* Lib_FileBrowserOnEvent: an entry pressed twice was not opened */
#define LIB_WINDOW_EVENT_OPEN_CLEAR 0x207u    /* cleared when a directory is opened */

#endif
