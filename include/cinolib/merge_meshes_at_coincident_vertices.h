/********************************************************************************
*  This file is part of CinoLib                                                 *
*  Copyright(C) 2016: Marco Livesu                                              *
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
*                                                                               *
*     and                                                                       *
*                                                                               *
*     Marianna Miola (marianna.miola@ge.imati.cnr.it)                           *
*                                                                               *
*     Italian National Research Council (CNR)                                   *
*     Institute for Applied Mathematics and Information Technologies (IMATI)    *
*     Via de Marini, 6                                                          *
*     16149 Genoa,                                                              *
*********************************************************************************/
#ifndef CINO_MERGE_MESHES_AT_COINCIDENT_VERTICES_H
#define CINO_MERGE_MESHES_AT_COINCIDENT_VERTICES_H

#include <cinolib/meshes/meshes.h>

namespace cinolib
{

template<class M, class V, class E, class P>
CINO_INLINE
void merge_meshes_at_coincident_vertices(const AbstractPolygonMesh<M,V,E,P> & m1,
                                         const AbstractPolygonMesh<M,V,E,P> & m2,
                                               AbstractPolygonMesh<M,V,E,P> & res);

//::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

template<class M, class V, class E, class F, class P>
CINO_INLINE
void merge_meshes_at_coincident_vertices(const AbstractPolyhedralMesh<M,V,E,F,P> & m1,
                                         const AbstractPolyhedralMesh<M,V,E,F,P> & m2,
                                               AbstractPolyhedralMesh<M,V,E,F,P> & res,
                                         const double proximity_thresh);
}

#ifndef  CINO_STATIC_LIB
#include "merge_meshes_at_coincident_vertices.cpp"
#endif

#endif // CINO_MERGE_MESHES_AT_COINCIDENT_VERTICES_H
