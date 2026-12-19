/********************************************************************************
*  This file is part of CinoLib                                                 *
*  Copyright(C) 2026: Marco Livesu                                              *
*                                                                               *
*  The MIT License                                                              *
*                                                                               *
*  Permission is hereby granted, free of charge, to any person obtaining a      *
*  copy of this software and associated documentation files (the "Software"),   *
*  to deal in the Software without restriction, including without limitation    *
*  the rights to use, copy, modify, merge, publish, distribute, sublicense,     *
*  and/or sell copies of the Software, and to permit persons to whom the        *
*  Software is furnished to do so, subject to the following conditions:         *
*                                                                               *
*  The above copyright notice and this permission notice shall be included in   *
*  all copies or substantial portions of the Software.                          *
*                                                                               *
*  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR   *
*  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,     *
*  FITNESS FOR A PARTICULAR PURPOSE AND NON INFRINGEMENT. IN NO EVENT SHALL THE *
*  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER       *
*  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING      *
*  FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS *
*  IN THE SOFTWARE.                                                             *
*                                                                               *
*  Author(s):                                                                   *
*                                                                               *
*     Marco Livesu (marco.livesu@gmail.com)                                     *
*     https://mlivesu.github.io                                                 *
*                                                                               *
*     Department of Mathematics and Computer Science                            *
*     University of Cagliari                                                    *
*     Via Ospedale, 72                                                          *
*     09124 Cagliari,                                                           *
*     Italy                                                                     *
*********************************************************************************/

#ifndef CINO_READ_OVM_H
#define CINO_READ_OVM_H

#include <sys/types.h>
#include <vector>
#include <cinolib/cino_inline.h>
#include <cinolib/geometry/vec_mat.h>

namespace cinolib
{

// Reading support for Open Volume Mesh (https://www.graphics.rwth-aachen.de/software/openvolumemesh/)
// Official documentation on the file structure available here:
//
//    www.graphics.rwth-aachen.de/media/openvolumemesh_static/Documentation/OpenVolumeMesh-Doc-Latest/file_format.html
//
// Only the ASCII format is supported. Properties (if any) are ignored.
//
// In OVM a cell is a list of half-faces, and the normal of each half-face (right hand rule)
// points INSIDE the cell. Conversely, in CinoLib polys_winding is true when the face normal
// points OUTSIDE the poly. Half-face 2*fid has the same vertex order as face fid, therefore
// it maps to winding=false, whereas half-face 2*fid+1 maps to winding=true.

// general polyhedra (faces listed explicitly, polys as lists of faces)
//
CINO_INLINE
void read_OVM(const char                     * filename,
              std::vector<vec3d>             & verts,
              std::vector<std::vector<uint>> & faces,
              std::vector<std::vector<uint>> & polys,
              std::vector<std::vector<bool>> & polys_winding);

//::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

// tetrahedral or hexahedral meshes (polys as lists of verts, in the CinoLib standard ordering,
// see TET_FACES and HEXA_FACES in standard_elements_tables.h). Mixed meshes are not supported
//
CINO_INLINE
void read_OVM(const char                     * filename,
              std::vector<vec3d>             & verts,
              std::vector<std::vector<uint>> & polys);
}

#ifndef  CINO_STATIC_LIB
#include "read_OVM.cpp"
#endif

#endif // CINO_READ_OVM_H
