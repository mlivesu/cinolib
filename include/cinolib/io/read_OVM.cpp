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
#include <cinolib/io/read_OVM.h>
#include <cinolib/io/io_utilities.h>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <set>

namespace cinolib
{

CINO_INLINE
void read_OVM(const char                     * filename,
              std::vector<vec3d>             & verts,
              std::vector<std::vector<uint>> & faces,
              std::vector<std::vector<uint>> & polys,
              std::vector<std::vector<bool>> & polys_winding)
{
    setlocale(LC_NUMERIC, "en_US.UTF-8"); // makes sure "." is the decimal separator

    verts.clear();
    faces.clear();
    polys.clear();
    polys_winding.clear();

    FILE *f = fopen(filename, "r");
    if(!f)
    {
        std::cerr << "ERROR : " << __FILE__ << ", line " << __LINE__ << " : read_OVM() : couldn't open input file " << filename << std::endl;
        exit(-1);
    }

    // read header
    char format[50];
    if(!seek_keyword(f, "OVM") || !eat_word(f, format) || strcmp(format, "ASCII")!=0)
    {
        std::cerr << "ERROR : " << __FILE__ << ", line " << __LINE__ << " : read_OVM() : only OVM ASCII files are supported " << filename << std::endl;
        fclose(f);
        exit(-1);
    }

    // read verts
    uint nv;
    if(!seek_keyword(f, "Vertices")) assert(false && "could not find keyword Vertices");
    if(!eat_uint(f, nv)) assert(false && "failed reading num verts");
    verts.reserve(nv);
    for(uint i=0; i<nv; ++i)
    {
        double x=0,y=0,z=0;
        if(!eat_double(f, x) ||
           !eat_double(f, y) ||
           !eat_double(f, z)) assert(false && "failed reading vert");
        verts.push_back(vec3d(x,y,z));
    }

    // read edges (only needed to resolve the half-edges of the faces)
    uint ne;
    if(!seek_keyword(f, "Edges")) assert(false && "could not find keyword Edges");
    if(!eat_uint(f, ne)) assert(false && "failed reading num edges");
    std::vector<uint> edges(2*ne);
    for(uint i=0; i<ne; ++i)
    {
        if(!eat_uint(f, edges.at(2*i  )) ||
           !eat_uint(f, edges.at(2*i+1))) assert(false && "failed reading edge");
        assert(edges.at(2*i)<nv && edges.at(2*i+1)<nv);
    }

    // read faces. Half-edge 2*eid goes from edges[2*eid] to edges[2*eid+1],
    // half-edge 2*eid+1 goes the other way round. A face is the sequence of
    // the source verts of its half-edges
    uint nf;
    if(!seek_keyword(f, "Faces")) assert(false && "could not find keyword Faces");
    if(!eat_uint(f, nf)) assert(false && "failed reading num faces");
    faces.reserve(nf);
    for(uint i=0; i<nf; ++i)
    {
        uint n_hedges;
        if(!eat_uint(f, n_hedges)) assert(false && "failed reading face");
        assert(n_hedges>=3);

        std::vector<uint> face;
        uint prev_end = 0;
        for(uint j=0; j<n_hedges; ++j)
        {
            uint heid;
            if(!eat_uint(f, heid)) assert(false && "failed reading face");
            assert(heid<2*ne);
            uint beg = edges.at(heid);   // heid even: edges[2*eid  ]; heid odd: edges[2*eid+1]
            uint end = edges.at(heid^1); // the other endpoint
            assert((j==0 || beg==prev_end) && "half-edges of a face do not form a chain");
            face.push_back(beg);
            prev_end = end;
        }
        assert(prev_end==face.front() && "half-edges of a face do not form a loop");
        faces.push_back(face);
    }

    // read polys
    uint np;
    if(!seek_keyword(f, "Polyhedra")) assert(false && "could not find keyword Polyhedra");
    if(!eat_uint(f, np)) assert(false && "failed reading num polys");
    polys.reserve(np);
    polys_winding.reserve(np);
    for(uint i=0; i<np; ++i)
    {
        uint n_hfaces;
        if(!eat_uint(f, n_hfaces)) assert(false && "failed reading poly");
        assert(n_hfaces>=4);

        std::vector<uint> p;
        std::vector<bool> p_winding;
        for(uint j=0; j<n_hfaces; ++j)
        {
            uint hfid;
            if(!eat_uint(f, hfid)) assert(false && "failed reading poly");
            assert(hfid<2*nf);
            p.push_back(hfid/2);
            p_winding.push_back(hfid%2==1); // see header for orientation conventions
        }
        polys.push_back(p);
        polys_winding.push_back(p_winding);
    }

    fclose(f);
}

//::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

CINO_INLINE
void read_OVM(const char                     * filename,
              std::vector<vec3d>             & verts,
              std::vector<std::vector<uint>> & polys)
{
    std::vector<std::vector<uint>> faces;
    std::vector<std::vector<uint>> polys_faces;
    std::vector<std::vector<bool>> polys_winding;
    read_OVM(filename, verts, faces, polys_faces, polys_winding);

    polys.clear();
    polys.reserve(polys_faces.size());
    for(uint pid=0; pid<polys_faces.size(); ++pid)
    {
        const std::vector<uint> & p = polys_faces.at(pid);

        bool is_tet = (p.size()==4);
        bool is_hex = (p.size()==6);
        for(uint fid : p)
        {
            if(faces.at(fid).size()!=3) is_tet = false;
            if(faces.at(fid).size()!=4) is_hex = false;
        }
        if(!is_tet && !is_hex)
        {
            std::cerr << "ERROR : " << __FILE__ << ", line " << __LINE__ << " : read_OVM() : poly " << pid << " is neither a tetrahedron nor a hexahedron" << std::endl;
            exit(-1);
        }
        if(pid>0 && (is_tet ? 4u : 8u) != polys.front().size())
        {
            std::cerr << "ERROR : " << __FILE__ << ", line " << __LINE__ << " : read_OVM() : mixed tet/hex meshes are not supported (use the polyhedral version of read_OVM)" << std::endl;
            exit(-1);
        }

        if(is_tet)
        {
            // the first three verts come from the first face, flipped if its normal
            // points outside, so that the fourth vert lies above it (positive volume)
            std::vector<uint> tet = faces.at(p.at(0));
            if(polys_winding.at(pid).at(0)) std::swap(tet.at(0), tet.at(1));

            // the fourth vert is the one of the second face not in the first face
            for(uint vid : faces.at(p.at(1)))
            {
                if(vid!=tet.at(0) && vid!=tet.at(1) && vid!=tet.at(2))
                {
                    tet.push_back(vid);
                    break;
                }
            }
            assert(tet.size()==4 && "degenerate tetrahedron");
            polys.push_back(tet);
        }
        else
        {
            // the first face is the bottom face (verts 0,1,2,3). In CinoLib its normal
            // points inside the hexa (see HEXA_FACES), as in OVM half-faces. Reverse it
            // if its winding is CCW, i.e. if its normal points outside
            std::vector<uint> hex = faces.at(p.at(0));
            if(polys_winding.at(pid).at(0)) std::reverse(hex.begin(), hex.end());

            // vert 4+i is the one connected to vert i by an edge not in the bottom face
            for(uint i=0; i<4; ++i)
            {
                uint vid = hex.at(i);
                int  top = -1;
                for(uint fid : p)
                {
                    const std::vector<uint> & f = faces.at(fid);
                    for(uint j=0; j<4; ++j)
                    {
                        if(f.at(j)!=vid) continue;
                        for(uint nbr : {f.at((j+1)%4), f.at((j+3)%4)})
                        {
                            if(std::find(hex.begin(), hex.begin()+4, nbr)!=hex.begin()+4) continue;
                            assert((top==-1 || top==(int)nbr) && "invalid hexahedron");
                            top = nbr;
                        }
                    }
                }
                assert(top>=0 && "invalid hexahedron");
                hex.push_back(top);
            }
            assert(std::set<uint>(hex.begin(), hex.end()).size()==8 && "invalid hexahedron");
            polys.push_back(hex);
        }
    }
}

}
