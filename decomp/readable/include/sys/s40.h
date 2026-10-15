/* S40: ref-counted caches (engine library). LibCache / LibCacheNode are in sdk_lib.h. Lib_CacheFindKey
 * walks the nodes with the cache's compare function (the key sits at node + LIB_CACHE_NODE_KEY);
 * Lib_CacheFindEntry finds the node holding an entry. The Lib_ResCache* wrappers and
 * Lib_MaterialLoadFromList work on g_libMaterialCache. */
#ifndef S40_H
#define S40_H

#define LIB_CACHE_NODE_KEY 0x10 /* bytes of LibCacheNode before the key */

#endif
