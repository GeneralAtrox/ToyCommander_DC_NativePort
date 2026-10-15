#include "game.h"

/* Applies the controller's root motion to an object's transform: objectMatrix = objectMatrix * ctrl->root.
 * The object's transform is copied first because the product is stored back over it. */
void Lib_AnimCtrlApplyRootMatrix(LibAnimCtrl *ctrl, f32 *objectMatrix)
{
    Transform *object = (Transform *)objectMatrix;
    Transform objectCopy;

    objectCopy = *object;
    Transform_Mul(object, &objectCopy, &ctrl->root);
}
