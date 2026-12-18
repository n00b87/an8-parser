#ifndef AN8_H_INCLUDED
#define AN8_H_INCLUDED

#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <string>
#include <irrlicht.h>
#include <cmath>
#include <cstdint>

#ifdef __ANDROID__
#include <SDL.h>
#else
#include <SDL2/SDL.h>
#endif // __ANDROID__

#ifdef IRRLICHT_SDK_VERSION
#define AN8_IRRLICHT
#endif // IRRLICHT_SDK_VERSION

//#define AN8_DEBUG 1
#define AN8_IRRLICHT

namespace an8
{

std::string ltrim(std::string l_string)
{
    if(l_string.find_first_not_of(" ") != std::string::npos)
        return l_string.substr(l_string.find_first_not_of(" "));
    return "";
}

std::string rtrim(std::string src)
{
    if(src.length()==0)
        return "";

    unsigned long i = 0;
    for(i = src.length()-1; ; i--)
    {
        if(src.substr(i,1).compare(" ") != 0 || i == 0)
            break;
    }
    return src.substr(0,i+1);
}

std::string trim(std::string t_string)
{
    return ltrim(rtrim(t_string));
}

std::string str_replace(std::string src, std::string tgt, std::string rpc)
{
    if(tgt.length()==0)
        return src;
    unsigned long found_inc = rpc.length() > 0 ? rpc.length() : 1;
    size_t found = 0;
    found = src.find(tgt);
    while( found != std::string::npos && found < src.length())
    {
        src = src.substr(0,found) + rpc + src.substr(found + tgt.length());
        found = src.find(tgt,found+found_inc);
    }
    return src;
}

struct an8_header
{
    std::string version;
    std::string build;
};

struct an8_description
{
    std::string text;
};

struct an8_grid
{
    int auto_grid;
    float model_grid_spacing;
    float scene_edit_grid_spacing;
    float ground_grid_size;
};

struct an8_environment
{
    an8_grid grid;
    int32_t framerate;
    int32_t limitplayback;
};

struct an8_texture
{
    std::string name;
    int32_t invert; //I am not actually sure what this is
    int32_t cubemap; //not sure what this is
    std::string file[6]; //will only use file[0] unless cubemap is non-zero
};

struct an8_color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

#define AN8_BLEND_MODE_DECAL 0
#define AN8_BLEND_MODE_DARKEN 1
#define AN8_BLEND_MODE_LIGHTEN 2

#define AN8_ALPHA_MODE_NONE 0
#define AN8_ALPHA_MODE_LAYER 1
#define AN8_ALPHA_MODE_FINAL 2

struct an8_texture_param
{
    uint8_t blend_mode;
    uint8_t alpha_mode;
    int32_t percent;
};

struct an8_surface_property
{
    an8_color color;
    float factor;
    std::string texturename;
    an8_texture_param textureparams;

};

struct an8_map
{
    std::string texturename;
    std::string kind;
    an8_texture_param textureparams;
};

struct an8_surface
{
    an8_surface_property ambient;
    an8_surface_property diffuse;
    an8_surface_property specular;
    an8_surface_property emissive;
    uint8_t alpha;
    float brilliance;
    float phongsize;
    std::vector<an8_map> surface_map;
    bool lockambdiff;
};

struct an8_material
{
    std::string name;
    an8_surface surface;
    an8_surface backsurface;
};

struct an8_point2i
{
    int32_t x;
    int32_t y;
};

struct an8_point2f
{
    double x;
    double y;
};

struct an8_point3f
{
    double x;
    double y;
    double z;
};

struct an8_point4f
{
    double x;
    double y;
    double z;
    double w;
};

struct an8_uv
{
    double u;
    double v;
};

struct an8_edge
{
    uint32_t point_index1;
    uint32_t point_index2;
    int32_t sharpness;
};

struct an8_pointdata
{
    int32_t point_index;
    int32_t normal_index; // index in normals
    int32_t texture_index; // texture index
};

#define AN8_FACE_SF_SHOW_BACK   1
#define AN8_FACE_SF_HAS_NORMALS 2
#define AN8_FACE_SF_HAS_TEXTURE 4

struct an8_facedata
{
    int32_t num_points;
    uint8_t flags; //bitmask
    uint32_t material_index;
    int32_t flat_normal_index; //index in normal array or -1 if no value is stored in an8 file
    std::vector<an8_pointdata> point_data;
};

struct an8_base
{
    an8_point3f origin;
    an8_point4f orientation;
};

struct an8_mesh
{
    std::string name;

    an8_base base;
    an8_base pivot;
    an8_material material; //used for new faces added to mesh; only name is used
    float smoothangle;
    std::vector<std::string> materialname;
    std::vector<an8_point3f> points;
    std::vector<an8_point3f> normals;
    std::vector<an8_edge> edges; //mostly unused
    std::vector<an8_uv> texcoords;
    std::vector<an8_facedata> faces;

    //irrlicht loader specific crap
    #ifdef AN8_IRRLICHT
    void* meshBuffer;
    #endif // AN8_IRRLICHT
};

struct an8_name
{
    std::string name;
};

struct an8_weightedBy
{
    std::string bone_name;
};

struct an8_boneWeight
{
    uint32_t bone_index; //This is the index in the weightedBy vector in namedobject
    double weight; //normalized
};

struct an8_vertexWeight
{
    std::vector<an8_boneWeight> boneWeight;
};

struct an8_meshWeights
{
    std::string name;
    std::vector<an8_vertexWeight> vertexWeight;
};


struct an8_meshbuffer_data
{
    irr::core::array<int> meshbuffer_vertex_id;
};

struct an8_namedobject
{
    std::string name;
    an8_name name_block;
    an8_base base;
    an8_base pivot;
    double scale;
    an8_material material;
    std::vector<an8_weightedBy> weightedBy;
    std::vector<an8_meshWeights> meshWeights;

    //irrlicht loader specific stuff
    #ifdef AN8_IRRLICHT
    std::vector<int> meshList_index;

    // Note: Each named object will only have one object but
    //       an object can have multiple meshes
    std::vector<irr::scene::SSkinMeshBuffer*> meshBufferList;
    std::vector<an8_meshbuffer_data> meshBufferData;  // 1 for each mesh buffer
    std::string base_bone; //base transformations will happen from this bone
    #endif // AN8_IRRLICHT
};

#define AN8_COMPONENT_TYPE_MESH         0
#define AN8_COMPONENT_TYPE_SPHERE       1
#define AN8_COMPONENT_TYPE_CYLINDER     2
#define AN8_COMPONENT_TYPE_CUBE         3
#define AN8_COMPONENT_TYPE_SUBDIVISION  4
#define AN8_COMPONENT_TYPE_PATH         5
#define AN8_COMPONENT_TYPE_TEXTCOM      6
#define AN8_COMPONENT_TYPE_MODIFIER     7
#define AN8_COMPONENT_TYPE_IMAGE        8
#define AN8_COMPONENT_TYPE_NAMEDOBJECT  9
#define AN8_COMPONENT_TYPE_GROUP        10

struct an8_component
{
    uint8_t type;
    an8_mesh mesh;
    //sphere
    //cylinder
    //cube
    //subdivision
    //path
    //textcom
    //modifier
    //image
    an8_namedobject named_object;
    //group

    an8_base base;
    an8_base pivot;
};

struct an8_object
{
    std::string name;
    std::vector<an8_material> material;
    std::vector<an8_component> component;
};

struct an8_dof
{
    std::string axis; //X, Y, or Z
    double min_angle;
    double default_angle;
    double max_angle;
    bool locked;
    bool unlimited;
};

struct an8_influence
{
    double center0;
    double inRadius0;
    double outRadius0;
    double center1;
    double inRadius1;
    double outRadius1;
};

struct an8_bone
{
    std::string name;
    double length;
    double diameter; // seems to be optional
    an8_point4f orientation;
    bool locked; //not important, just here for completion
    std::vector<an8_dof> dof;
    an8_influence influence;
    std::vector<an8_component> component;
    std::vector<an8_bone> bone;

    //irrlicht stuff
    #ifdef AN8_IRRLICHT
    irr::core::vector3df pos;
    irr::core::quaternion rot;
    #endif // AN8_IRRLICHT
};

struct an8_figure
{
    std::string name;
    std::vector<an8_material> material;
    an8_bone bone;
    bool useWeights;
};

struct an8_floatkey
{
    uint32_t frame_index;
    double value;
    std::string mod_string;
};

struct an8_pointkey
{
    uint32_t frame_index;
    an8_point3f value;
    an8_point3f forward_vector;
    an8_point3f reverse_vector;
    std::string mod_string;
};

struct an8_qkey
{
    uint32_t frame_index;
    an8_point4f value;
    std::string mod_string;
};

struct an8_booleankey
{
    uint32_t frame_index;
    bool value;
    std::string mod_string;
};

#define TRACK_TYPE_NONE         0
#define TRACK_TYPE_FLOAT        1
#define TRACK_TYPE_POINT        2
#define TRACK_TYPE_QUATERNION   3
#define TRACK_TYPE_BOOLEAN      4

struct an8_track
{
    int track_type;
    std::vector<an8_floatkey> floatkey;
    std::vector<an8_pointkey> pointkey;
    std::vector<an8_qkey> qkey;
    std::vector<an8_booleankey> booleankey;
};

struct an8_jointangle
{
    std::string bone_name;
    std::string axis;
    an8_track track;
};

struct an8_sequence
{
    std::string name;
    std::string figure_name;
    uint32_t num_frames;
    std::vector<an8_jointangle> jointangle;
};

struct an8_panorama
{
    double left_longitude;
    double right_longitude;
    double bottom_latitude;
    double top_latitude;
};

#define IMAGE_TYPE_NORMAL   0
#define IMAGE_TYPE_PANORAMA 1

struct an8_image
{
    std::string filename;
    uint32_t image_type;;
    an8_panorama panorama;
};

struct an8_fog
{
    an8_color color;
    double fog_start;
    double fog_end;
    uint32_t fog_percent;
    bool radial;
};


struct an8_controller
{
    std::string name;
    an8_track track;
};

struct an8_namedsequence
{
    std::string name;
    uint32_t frame_num;
};

#define ELEMENT_TYPE_CAMERA 1
#define ELEMENT_TYPE_FIGURE 2
#define ELEMENT_TYPE_OBJECT 3
#define ELEMENT_TYPE_LIGHT  4
#define ELEMENT_TYPE_NULL   0

#define ORIENT_RELATIVE_TO_FACESPATH    1
#define ORIENT_RELATIVE_TO_FACESTARGET  2
#define ORIENT_RELATIVE_TO_ORIENTTARGET 3

#define LIGHT_TYPE_INFINITE 1
#define LIGHT_TYPE_LOCAL    2
#define LIGHT_TYPE_SPOT     3

struct an8_element
{
    uint32_t element_type;
    std::string name;
    an8_point3f loc;
    an8_point4f orientation;
    bool roll;
    uint32_t orient_relative_to;
    std::string bound_target; //if it has the facestarget or orienttarget chunk
    double scale;
    bool locked;

    double fov; // camera

    an8_color color; // light
    uint32_t light_type;
    double in_radius;
    double out_radius;
    double in_angle;
    double out_angle;
    bool cast_shadow;
    bool raytrace_shadow;
    bool soft_edges;
    double soft_size;
    uint32_t min_samples;
    uint32_t max_samples;
    bool monte_carlo;

    std::string obj_name; // object
    bool visible;
    bool receive_shadow;

    std::vector<an8_namedsequence> named_sequence; // figure

    std::vector<an8_controller> controller;
    std::vector<an8_element> element; //child elements
};

struct an8_scene
{
    std::string name;
    uint32_t num_frames;
    bool groundgrid;
    double shadowbias;
    an8_color background;
    an8_image image;
    an8_fog fog;
    double znear;
    double zfar;
    std::vector<an8_element> elements;
};


#ifdef AN8_IRRLICHT
struct an8_irr_joint_data
{
    std::vector<an8_namedobject> namedobject;
    an8_bone bone;
    irr::scene::ISkinnedMesh::SJoint *joint;

    //irrlicht specific stuff
    int32_t namedobject_index; //index of named object used during an8_calculate_weight()
    //vector<irr::u32> meshBufferIndex; //This is a list of meshes weighted by this bone
    irr::scene::ISkinnedMesh::SJoint *parent_joint;
    double parent_length;
    irr::core::matrix4 GlobalMatrix;

};
#endif // AN8_IRRLICHT


struct an8_project
{
	bool exists;

    an8_header header;
    an8_description description;
    an8_environment environment;
    std::vector<an8_texture> textures;
    std::vector<an8_material> materials;
    std::vector<an8_object> objects;

    std::vector<an8_figure> figures;
    std::vector<an8_sequence> sequences;
    std::vector<an8_scene> scenes;

    //The following are not part of anim8or structs but just used for storing temp data when loading irrlicht mesh
    #ifdef AN8_IRRLICHT
    std::vector<an8_irr_joint_data> irr_joint_data;
    an8::an8_figure node_figure; // I am going to store the figure the current bones are from here
    #endif // AN8_IRRLICHT
};

struct an8_file_block
{
    int type;
    int start_index = -1;
    int end_index = -1;
    std::string name;
    std::string obj_name;
    std::string value;
    std::string value2;
    std::string value3;
    an8_file_block* parent;
    std::vector<an8_file_block> block;
};


void getHeader(an8_project* project, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("header")==0)
        {
            for(int j = 0; j < c_block->block.size(); j++)
            {
                if(c_block->block[j].name.compare("version")==0)
                    project->header.version = c_block->block[j].obj_name;
                else if(c_block->block[j].name.compare("build")==0)
                    project->header.build = c_block->block[j].obj_name;

                #ifdef AN8_DEBUG
                cout << "header attribute[" << c_block->block[j].name << "] = " << c_block->block[j].obj_name << endl;
                #endif
            }
            break;
        }
    }

}


void getTextureParam(an8_texture_param* t_param, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("blendmode")==0)
        {
            if(c_block->value.compare("decal")==0)
                t_param->blend_mode = AN8_BLEND_MODE_DECAL;
            else if(c_block->value.compare("darken")==0)
                t_param->blend_mode = AN8_BLEND_MODE_DARKEN;
            else if(c_block->value.compare("lighten")==0)
                t_param->blend_mode = AN8_BLEND_MODE_LIGHTEN;
        }
        else if(c_block->name.compare("alphamode")==0)
        {
            if(c_block->value.compare("none")==0)
                t_param->alpha_mode = AN8_ALPHA_MODE_NONE;
            else if(c_block->value.compare("layer")==0)
                t_param->alpha_mode = AN8_ALPHA_MODE_LAYER;
            else if(c_block->value.compare("final")==0)
                t_param->alpha_mode = AN8_ALPHA_MODE_FINAL;
        }
        else if(c_block->name.compare("percent")==0)
        {
            t_param->percent = atoi(c_block->value.c_str());
        }
    }

}


void getSurfaceProperty(an8_surface_property* surf_property, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("rgb")==0)
        {
            std::string c_value = c_block->value + " ";
            std::string c_num = "";
            uint8_t c[3];
            int ci = 0;
            //std::cout << "c_value = " << c_value << std::endl;
            for(int j = 0; j < c_value.length(); j++)
            {
                if(c_value.substr(j,1).compare(" ")==0)
                {
                    c[ci] = atoi(c_num.c_str());
                    ci++;

                    c_num = "";

                    if(ci >= 3)
                        break;
                }
                else
                    c_num += c_value.substr(j,1);

            }

            an8_color color;
            color.r = c[0];
            color.g = c[1];
            color.b = c[2];
            //std::cout << "color = " << (int)c[0] << ", " << (int)c[1] << ", " << (int)c[2] << std::endl;
            surf_property->color = color;
        }
        else if(c_block->name.compare("factor")==0)
        {
            surf_property->factor = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("texturename")==0)
        {
            surf_property->texturename = c_block->obj_name;
        }
        else if(c_block->name.compare("textureparams")==0)
        {
            an8_texture_param t_param;

            getTextureParam(&t_param, c_block);

            surf_property->textureparams = t_param;
        }
    }

}

void getMap(an8_map* surface_map, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("kind")==0)
        {
            surface_map->kind = c_block->obj_name;
        }
        else if(c_block->name.compare("texturename")==0)
        {
            surface_map->texturename = c_block->obj_name;
        }
        else if(c_block->name.compare("textureparams")==0)
        {
            an8_texture_param t_param;
            getTextureParam(&t_param, c_block);
            surface_map->textureparams = t_param;
        }
    }

}

void getSurface(an8_material* mat, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("surface")==0 || c_block->name.compare("backsurface")==0)
        {
            an8_surface surface;

            an8_surface_property default_property;
            default_property.color.r = 0;
            default_property.color.g = 0;
            default_property.color.b = 0;

            surface.ambient = default_property;
            surface.diffuse = default_property;
            surface.emissive = default_property;
            surface.specular = default_property;

            surface.alpha = 255;
            surface.brilliance = 1.0;
            surface.lockambdiff = false;

            for(int j = 0; j < c_block->block.size(); j++)
            {
                if(c_block->block[j].name.compare("ambient")==0)
                {
                    an8_surface_property surf_property;
                    getSurfaceProperty(&surf_property, &c_block->block[j]);
                    surface.ambient = surf_property;
                }
                else if(c_block->block[j].name.compare("diffuse")==0)
                {
                    an8_surface_property surf_property;
                    getSurfaceProperty(&surf_property, &c_block->block[j]);
                    surface.diffuse = surf_property;
                }
                else if(c_block->block[j].name.compare("specular")==0)
                {
                    an8_surface_property surf_property;
                    getSurfaceProperty(&surf_property, &c_block->block[j]);
                    surface.specular = surf_property;
                }
                else if(c_block->block[j].name.compare("emissive")==0)
                {
                    an8_surface_property surf_property;
                    getSurfaceProperty(&surf_property, &c_block->block[j]);
                    surface.emissive = surf_property;
                }
                else if(c_block->block[j].name.compare("alpha")==0)
                {
                    surface.alpha = (uint8_t)atoi(c_block->block[i].value.c_str());
                }
                else if(c_block->block[j].name.compare("brilliance")==0)
                {
                    surface.brilliance = atof(c_block->block[j].value.c_str());
                }
                else if(c_block->block[j].name.compare("phongsize")==0)
                {
                    surface.phongsize = atof(c_block->block[j].value.c_str());
                }
                else if(c_block->block[j].name.compare("map")==0)
                {
                    an8_map surface_map;
                    getMap(&surface_map, &c_block->block[j]);
                    surface.surface_map.push_back(surface_map);
                }
            }

            if(c_block->name.compare("backsurface")==0)
                mat->backsurface = surface;
            else
                mat->surface = surface;
        }
    }

}

void getMaterial(an8_object* obj, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("material")==0)
        {
            an8_material mat;
            mat.name = c_block->obj_name;
            getSurface(&mat, c_block);
            obj->material.push_back(mat);
        }
    }

}

void getMaterial(an8_figure* figure, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("material")==0)
        {
            an8_material mat;
            mat.name = c_block->obj_name;
            getSurface(&mat, c_block);
            figure->material.push_back(mat);
        }
    }

}

void getBase(an8_base* base, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    base->origin.x = 0;
    base->origin.y = 0;
    base->origin.z = 0;
    base->orientation.x = 0;
    base->orientation.y = 0;
    base->orientation.z = 0;
    base->orientation.w = 0;

    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("origin")==0)
        {
            std::string token = "";
            double v_point[3];
            v_point[0] = 0;
            v_point[1] = 0;
            v_point[2] = 0;
            int vi = 0;
            std::string c_value = c_block->value + " ";

            for(int n = 0; n < c_value.length(); n++)
            {
                std::string c = c_value.substr(n, 1);

                if(c.compare("(")==0 || c.compare(")")==0 )
                    continue;
                else if(c.compare(" ")==0)
                {
                    v_point[vi] = atof(token.c_str());
                    vi++;
                    token = "";

                    if(vi >= 3)
                        break;
                }
                else
                    token += c;
            }

            base->origin.x = v_point[0];
            base->origin.y = v_point[1];
            base->origin.z = v_point[2];
        }
        else if(c_block->name.compare("orientation")==0)
        {
            std::string token = "";
            double v_point[4];
            v_point[0] = 0;
            v_point[1] = 0;
            v_point[2] = 0;
            v_point[3] = 0;
            int vi = 0;
            std::string c_value = c_block->value + " ";

            for(int n = 0; n < c_value.length(); n++)
            {
                std::string c = c_value.substr(n, 1);

                if(c.compare("(")==0 || c.compare(")")==0 )
                    continue;
                else if(c.compare(" ")==0)
                {
                    v_point[vi] = atof(token.c_str());
                    vi++;
                    token = "";

                    if(vi >= 4)
                        break;
                }
                else
                    token += c;
            }

            base->orientation.x = v_point[0];
            base->orientation.y = v_point[1];
            base->orientation.z = v_point[2];
            base->orientation.w = v_point[3];
        }
    }

}


void getMaterialList(std::vector<std::string>* mat_list, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("materialname")==0)
        {
            #ifdef AN8_DEBUG
            //cout << "material list add -> " << c_block->obj_name << endl;
            #endif // AN8_DEBUG
            mat_list->push_back(c_block->obj_name);
        }
    }

}

void getPoints3f(std::vector<an8_point3f>* points, an8_file_block* block)
{
    double v[3];
    int vi = 0;
    std::string arg;
    arg.reserve(32);

    bool in_scope = false;
    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            in_scope = true;
            arg.clear();
            vi = 0;
            v[0] = 0;
            v[1] = 0;
            v[2] = 0;
        }
        else if(c==')')
        {
            in_scope = false;

            if(vi < 3)
            {
                v[2] = atof(arg.c_str());
            }

            an8_point3f p;
            p.x = v[0];
            p.y = v[1];
            p.z = v[2];
            points->push_back(p);
        }
        else if(c==' ' && in_scope)
        {
            v[vi] = atof(arg.c_str());
            arg.clear();
            vi++;
        }
        else
            arg += c;
    }

}

void getPoints4f(std::vector<an8_point4f>* points, an8_file_block* block)
{
    double v[4];
    int vi = 0;
    std::string arg;
    arg.reserve(32);

    bool in_scope = false;
    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            in_scope = true;
            arg.clear();
            vi = 0;
            v[0] = 0;
            v[1] = 0;
            v[2] = 0;
            v[3] = 0;
        }
        else if(c==')')
        {
            in_scope = false;

            if(vi < 4)
            {
                v[3] = atof(arg.c_str());
            }

            an8_point4f p;
            p.x = v[0];
            p.y = v[1];
            p.z = v[2];
            p.w = v[3];
            points->push_back(p);
        }
        else if(c==' ' && in_scope)
        {
            v[vi] = atof(arg.c_str());
            arg.clear();
            vi++;
        }
        else
            arg += c;
    }

}

void getEdges(std::vector<an8_edge>* edges, an8_file_block* block)
{
    uint32_t v[3];
    int vi = 0;
    std::string arg;
    arg.reserve(16);

    bool in_scope = false;
    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            in_scope = true;
            arg.clear();
            vi = 0;
            v[0] = 0;
            v[1] = 0;
            v[2] = -1; //default edge sharpness

        }
        else if(c==')')
        {
            in_scope = false;

            v[vi] = atoi(arg.c_str());

            an8_edge e;
            e.point_index1 = v[0];
            e.point_index2 = v[1];
            e.sharpness = v[2];
            edges->push_back(e);

            arg.clear();
        }
        else if(c==' ' && in_scope)
        {
            v[vi] = atoi(arg.c_str());
            arg.clear();
            vi++;
        }
        else
            arg += c;

    }

}

void getUV(std::vector<an8_uv>* texcoords, an8_file_block* block)
{
    double v[2];
    int vi = 0;
    std::string arg;
    arg.reserve(16);

    bool in_scope = false;
    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            in_scope = true;
            arg.clear();
            vi = 0;
            v[0] = 0;
            v[1] = 0;
        }
        else if(c==')')
        {
            in_scope = false;

            if(vi < 2)
            {
                v[1] = atof(arg.c_str());
            }

            an8_uv t;
            t.u = v[0];
            t.v = v[1];
            texcoords->push_back(t);
        }
        else if(c==' ' && in_scope)
        {
            v[vi] = atof(arg.c_str());
            arg.clear();
            vi++;
        }
        else
            arg += c;
    }

}

void getPoints2i(std::vector<an8_point2i>* points, an8_file_block* block)
{
    int32_t v[2];
    int vi = 0;
    std::string arg;
    arg.reserve(16);

    bool in_scope = false;
    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            in_scope = true;
            arg.clear();
            vi = 0;
            v[0] = 0;
            v[1] = 0;
        }
        else if(c==')')
        {
            in_scope = false;

            if(vi < 2)
            {
                v[1] = atoi(arg.c_str());
            }

            an8_point2i p;
            p.x = v[0];
            p.y = v[1];
            points->push_back(p);
        }
        else if(c==' ' && in_scope)
        {
            v[vi] = atoi(arg.c_str());
            arg.clear();
            vi++;
        }
        else
            arg += c;
    }

}

void getFaces(std::vector<an8_facedata>* faces, an8_file_block* block)
{
    int v[4];

    int f_data[4];
    std::vector<an8_pointdata> point_data;

    int vi = 0;
    int fi = 0;
    std::string arg = "";

    bool in_pdata = false;
    bool in_scope = false;

    bool normal_flag = false;
    bool texture_flag = false;

    bool flag_set = false;

    const std::string& value = block->value;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            if(in_pdata)
            {
                in_scope = true;
                arg = "";
                vi = 0;
                v[0] = 0;
                v[1] = 0;
                v[2] = 0;
            }
            else
                in_pdata = true;
        }
        else if(c==')')
        {
            if(in_scope)
            {
                in_scope = false;

                //f_data[1] (flag bitmask) should have been set by now
                if(!flag_set)
                {
                    normal_flag = (f_data[1] >> 1);
                    texture_flag = (f_data[1] >> 2);
                    flag_set = true;
                }

                an8_pointdata p;

                if(i > 0)
                {
                    if(value[i-1] != ' ') //if the last character was not space then we need to read the last arg
                    {
                        v[vi] = atoi(arg.c_str());
                        vi++;
                    }

                }

                //an8_pointdata p;
                p.point_index = v[0];

                if(vi < 3)
                {
                    if(normal_flag)
                    {
                        p.normal_index = v[1];
                        p.texture_index = -1;
                    }
                    else
                    {
                        p.texture_index = v[1];
                        p.normal_index = -1;
                    }
                }
                else
                {
                    p.normal_index = v[1];
                    p.texture_index = v[2];
                }

                point_data.push_back(p);
            }
            else
            {
                in_pdata = false;
                fi = 0;
                vi = 0;

                an8_facedata face;
                face.num_points = f_data[0];
                face.flags = f_data[1];
                face.material_index = f_data[2];
                face.flat_normal_index = f_data[3];

                for(int fp = 0; fp < point_data.size(); fp++)
                    face.point_data.push_back(point_data[fp]);


                #ifdef AN8_DEBUG
                /*
                if(faces->size() < 5)
                {
                    cout << "Face [" << faces->size() << "] = " <<
                            (int)face.num_points << ", " <<
                            (int)face.flags << ", " <<
                            (int)face.material_index << ", " <<
                            (int)face.flat_normal_index << ", ( ";

                    for(int fp = 0; fp < face.point_data.size(); fp++)
                        cout << "(" << (int)face.point_data[fp].point_index << " " <<
                                       (int)face.point_data[fp].mt_index << ") ";

                    cout << ")" << endl;
                }
                */
                #endif // AN8_DEBUG

                faces->push_back(face);

                point_data.clear();
                arg = "";
            }
        }
        else if(c==' ')
        {
            if(arg.empty())
                continue;

            if(in_pdata && in_scope)
            {
                v[vi] = atoi(arg.c_str());
                arg.clear();
                vi++;
            }
            else if(!in_pdata)
            {
                if(fi >= 4)
                    continue;

                f_data[fi] = atoi(arg.c_str());
                arg.clear();
                fi++;
            }
        }
        else
            arg += c;
    }

}

void getMesh(an8_mesh* mesh, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("name")==0)
        {
            mesh->name = c_block->obj_name;
        }
        else if(c_block->name.compare("base")==0)
        {
            an8_base base;
            getBase(&base, c_block);
            mesh->base = base;
        }
        else if(c_block->name.compare("pivot")==0)
        {
            an8_base base;
            getBase(&base, c_block);
            mesh->pivot = base;
        }
        else if(c_block->name.compare("material")==0)
        {
            an8_material mat;
            mat.name = c_block->obj_name;
            getSurface(&mat, c_block);
            mesh->material = mat;
        }
        else if(c_block->name.compare("smoothangle")==0)
        {
            mesh->smoothangle = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("materiallist")==0)
        {
            getMaterialList(&mesh->materialname, c_block);
        }
        else if(c_block->name.compare("points")==0)
        {
            getPoints3f(&mesh->points, c_block);
        }
        else if(c_block->name.compare("normals")==0)
        {
            getPoints3f(&mesh->normals, c_block);
        }
        else if(c_block->name.compare("edges")==0)
        {
            getEdges(&mesh->edges, c_block);
        }
        else if(c_block->name.compare("texcoords")==0)
        {
            getUV(&mesh->texcoords, c_block);
        }
        else if(c_block->name.compare("faces")==0)
        {
            getFaces(&mesh->faces, c_block);
        }
    }

}

static void an8_flush_weight_arg(std::string& arg, int& arg_num, an8_boneWeight& bone_weight, an8_vertexWeight& vert_weight)
{
    if(arg.empty())
        return;

    if(arg_num==0)
    {
        // vertex count; not used
    }
    else if( (arg_num % 2) > 0)
        bone_weight.bone_index = atoi(arg.c_str());
    else
    {
        bone_weight.weight = atof(arg.c_str());
        vert_weight.boneWeight.push_back(bone_weight);
    }

    arg.clear();
    arg_num++;
}

void getWeights(an8_meshWeights* meshWeight, an8_file_block* block)
{
    meshWeight->name = block->obj_name;

    const std::string& value = block->value;

    int p_scope = 0;
    int arg_num = 0;
    bool has_data = false;
    std::string arg;
    arg.reserve(32);
    an8_boneWeight bone_weight;
    an8_vertexWeight vert_weight;

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c=='(')
        {
            p_scope++;
            if(p_scope == 1)
            {
                arg.clear();
                arg_num = 0;
                has_data = false;
                vert_weight.boneWeight.clear();
            }
            else
                an8_flush_weight_arg(arg, arg_num, bone_weight, vert_weight);
        }
        else if(c==')')
        {
            p_scope--;
            if(p_scope == 0)
            {
                an8_flush_weight_arg(arg, arg_num, bone_weight, vert_weight);
                if(has_data)
                    meshWeight->vertexWeight.push_back(vert_weight);
            }
            else if(p_scope > 0)
                an8_flush_weight_arg(arg, arg_num, bone_weight, vert_weight);
        }
        else if(p_scope > 0)
        {
            if(c==' ')
                an8_flush_weight_arg(arg, arg_num, bone_weight, vert_weight);
            else
            {
                arg += c;
                has_data = true;
            }
        }
    }

}

void getNamedObject(an8_namedobject* named_object, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    named_object->name = block->obj_name;

    named_object->material.name = "";

    named_object->base.origin.x = 0;
    named_object->base.origin.y = 0;
    named_object->base.origin.z = 0;
    named_object->base.orientation.x = 0;
    named_object->base.orientation.y = 0;
    named_object->base.orientation.z = 0;
    named_object->base.orientation.w = 0;

    named_object->pivot.origin.x = 0;
    named_object->pivot.origin.y = 0;
    named_object->pivot.origin.z = 0;
    named_object->pivot.orientation.x = 0;
    named_object->pivot.orientation.y = 0;
    named_object->pivot.orientation.z = 0;
    named_object->pivot.orientation.w = 0;
    named_object->scale = 1.0;

    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("name")==0)
        {
            named_object->name_block.name = c_block->obj_name;
        }
        else if(c_block->name.compare("base")==0)
        {
            an8_base base;
            getBase(&base, c_block);
            named_object->base = base;
        }
        else if(c_block->name.compare("pivot")==0)
        {
            an8_base base;
            getBase(&base, c_block);
            named_object->pivot = base;
        }
        else if(c_block->name.compare("material")==0)
        {
            an8_material mat;
            mat.name = c_block->obj_name;
            getSurface(&mat, c_block);
            named_object->material = mat;
        }
        else if(c_block->name.compare("scale")==0)
        {
            named_object->scale = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("weightedby")==0)
        {
            an8_weightedBy wb;
            wb.bone_name = c_block->obj_name;
            named_object->weightedBy.push_back(wb);
        }
        else if(c_block->name.compare("weights")==0)
        {
            an8_meshWeights weights;
            getWeights(&weights, c_block);
            named_object->meshWeights.push_back(weights);
        }
    }

}

void getComponent(std::vector<an8_component>* component_list, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("mesh")==0)
        {
            component_list->push_back(an8_component());
            an8_component& component = component_list->back();
            component.type = AN8_COMPONENT_TYPE_MESH;

            component.mesh.base.origin.x = 0;
            component.mesh.base.origin.y = 0;
            component.mesh.base.origin.z = 0;
            component.mesh.base.orientation.x = 0;
            component.mesh.base.orientation.y = 0;
            component.mesh.base.orientation.z = 0;
            component.mesh.base.orientation.w = 0;

            getMesh(&component.mesh, c_block);
        }
        else if(c_block->name.compare("namedobject")==0)
        {
            component_list->push_back(an8_component());
            an8_component& component = component_list->back();
            component.type = AN8_COMPONENT_TYPE_NAMEDOBJECT;
            an8_namedobject& named_object = component.named_object;

            getNamedObject(&named_object, c_block);

            #ifdef AN8_DEBUG
            cout << "--NAMED OBJECT--" << endl;
            cout << "Obj Name: " << named_object.name << endl;
            cout << "Name Block: " << named_object.name_block.name << endl;
            cout << "Base: " << named_object.base.origin.x << ", "
                              << named_object.base.origin.y << ", "
                              << named_object.base.origin.z << endl;
            cout << "Pivot: " << named_object.pivot.origin.x << ", "
                              << named_object.pivot.origin.y << ", "
                              << named_object.pivot.origin.z << endl;
            cout << "Material: " << named_object.material.name << endl;

            for(int wb_index = 0; wb_index < named_object.weightedBy.size(); wb_index++)
            {
                cout << "Weighted By: " << named_object.weightedBy[wb_index].bone_name << endl;
            }

            cout << endl << endl;
            #endif // AN8_DEBUG

        }
    }

}

void getObject(an8_project* project, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("object")==0)
        {
            project->objects.push_back(an8_object());
            an8_object& obj = project->objects.back();
            obj.name = c_block->obj_name;
            getMaterial(&obj, c_block); //std::cout << "obj[" << obj.name << "] -> " << obj.material.size() << std::endl;
            getComponent(&obj.component, c_block);

            //set mesh materials from object material list here
            for(int c_index = 0; c_index < (int)obj.component.size(); c_index++)
            {
                if(obj.component[c_index].type == AN8_COMPONENT_TYPE_MESH)
                {
                    for(int mat_index = 0; mat_index < (int)obj.material.size(); mat_index++)
                    {
                        if(obj.component[c_index].mesh.material.name.compare(obj.material[mat_index].name)==0)
                            obj.component[c_index].mesh.material = obj.material[mat_index];
                    }
                }
            }

            //------------------------------------------------
        }
    }

}

void getDOF(std::vector<an8_dof>* dof, an8_file_block* block)
{
    int vi = 0;
    std::string arg = "";


    an8_dof tmp_dof;
    tmp_dof.axis = block->obj_name;
    tmp_dof.default_angle = 0;
    tmp_dof.locked = false;
    tmp_dof.max_angle = 0;
    tmp_dof.min_angle = 0;
    tmp_dof.unlimited = false;

    std::string value2 = block->value2 + " ";

    for(int i = 0; i < value2.length(); i++)
    {
        std::string c = value2.substr(i,1);

        if(c.compare(" ")==0 && arg.compare("") != 0)
        {
            if(arg.compare("unlimited")==0)
                tmp_dof.unlimited = true;
            else if(arg.compare("locked")==0)
                tmp_dof.locked = true;
            else
            {
                switch(vi)
                {
                    case 0:
                        tmp_dof.min_angle = atof(arg.c_str());
                        break;
                    case 1:
                        tmp_dof.default_angle = atof(arg.c_str());
                        break;
                    case 2:
                        tmp_dof.max_angle = atof(arg.c_str());
                        break;
                }

                vi++;
            }
            arg = "";
        }
        else if(c.compare(" ") != 0)
            arg += c;
    }

    dof->push_back(tmp_dof);

}

void getInfluence(an8_influence* inf, an8_file_block* block)
{
    double v[6];
    int vi = 0;
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    v[4] = 0;
    v[5] = 0;
    std::string arg = "";
    std::string b_value = trim(block->value) + " ;";

    for(int i = 0; i < b_value.length(); i++)
    {
        std::string c = b_value.substr(i,1);

        if(c.compare(";")==0)
        {
            inf->center0 = v[0];
            inf->inRadius0 = v[1];
            inf->outRadius0 = v[2];
            inf->center1 = v[3];
            inf->inRadius1 = v[4];
            inf->outRadius1 = v[5];
            break;
        }
        else if(c.compare(" ")==0)
        {
            v[vi] = atof(arg.c_str());
            arg = "";
            vi++;
        }
        else
            arg += c;
    }

}

int getBone(an8_bone* bone, an8_file_block* block)
{
    if(block->block.size() == 0)
        return 0;

    an8_file_block* c_block;

    bone->name = block->obj_name;

    #ifdef AN8_DEBUG
    cout << endl << "BONE [" << bone->name << "]" << endl;
    #endif // AN8_DEBUG

    an8_base base;
    getBase(&base, block);
    bone->orientation = base.orientation;

    bone->influence.center0 = 0;
    bone->influence.center1 = 0;
    bone->influence.inRadius0 = 0;
    bone->influence.inRadius1 = 0;
    bone->influence.outRadius0 = 0;
    bone->influence.outRadius1 = 0;

    int ret_val = 0;

    getComponent(&bone->component, block);

    for(int i = 0; i < bone->component.size(); i++)
    {
        if(bone->component[i].type == AN8_COMPONENT_TYPE_NAMEDOBJECT)
        {
            if(bone->component[i].named_object.meshWeights.size() > 0)
            {
                ret_val = 1;
                break;
            }
        }
    }

    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("bone")==0)
        {
            bone->bone.push_back(an8_bone());

            if(getBone(&bone->bone.back(), c_block) > 0)
                ret_val = 1;
        }
        else if(c_block->name.compare("length")==0)
        {
            bone->length = atof(c_block->value.c_str());
            #ifdef AN8_DEBUG
            cout << "length: " << bone->length << endl;
            #endif // AN8_DEBUG
        }
        else if(c_block->name.compare("diameter")==0)
        {
            bone->diameter = atof(c_block->obj_name.c_str());
        }
        else if(c_block->name.compare("locked")==0)
        {
            bone->locked = true;
        }
        else if(c_block->name.compare("dof")==0)
        {
            getDOF(&bone->dof, c_block);

            an8_dof dof = bone->dof[bone->dof.size()-1];
            #ifdef AN8_DEBUG
            cout << "-->DOF: " << dof.axis << " "
                 << dof.min_angle << " "
                 << dof.default_angle << " "
                 << dof.max_angle << " "
                 << (dof.locked ? "true" : "false" ) << " "
                 << (dof.unlimited ? "true" : "false") << endl;
            #endif // AN8_DEBUG
        }
        else if(c_block->name.compare("influence")==0)
        {
            getInfluence(&bone->influence, c_block);

            an8_influence inf = bone->influence;
            #ifdef AN8_DEBUG
            cout << "-->INFLUENCE = " << inf.center0 << ", "
                                      << inf.inRadius0 << ", "
                                      << inf.outRadius0 << ", "
                                      << inf.center1 << ", "
                                      << inf.inRadius1 << ", "
                                      << inf.outRadius1 << endl;
            #endif // AN8_DEBUG
        }
    }

    return ret_val;

}

void getFigure(an8_project* project, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("figure")==0)
        {
            #ifdef AN8_DEBUG
            //cout << "figure_name = " << c_block->obj_name << endl;
            #endif // AN8_DEBUG

            project->figures.push_back(an8_figure());
            an8_figure& figure = project->figures.back();
            figure.name = c_block->obj_name;
            figure.useWeights = false;
            getMaterial(&figure, c_block);

            an8_file_block* c2_block;

            for(int i = 0; i < (int)c_block->block.size(); i++)
            {
                c2_block = &c_block->block[i];
                if(c2_block->name.compare("bone")==0)
                {
                    figure.useWeights = (bool)getBone(&figure.bone, c2_block);
                    break;
                }
            }

        }

    }

}

void getFloatKey(an8_floatkey* key, an8_file_block* block)
{

    an8_file_block* c_block;

    std::string value = trim(block->value) + " ";

    int key_index = 0;

    std::string c_arg = "";

    int m_start = block->value3.find_first_of("\"") + 1;
    int m_end = block->value3.substr(m_start).find_first_of("\"")+1;

    if(m_start != std::string::npos && m_end != std::string::npos)
        key->mod_string = block->value3.substr(m_start, m_end-m_start);
    else
        key->mod_string = "";

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c==' ')
        {
            switch(key_index)
            {
                case 0:
                    key->frame_index = atoi(c_arg.c_str());
                    break;
                case 1:
                    key->value = atof(c_arg.c_str());
                    break;
            }
            c_arg.clear();
            key_index++;
        }
        else
            c_arg += c;
    }

}

void getPointKey(an8_pointkey* key, an8_file_block* block)
{

    an8_file_block* c_block;

    std::string value = trim(block->value) + " ";

    int key_index = 0;

    std::string c_arg = "";

    int m_start = block->value3.find_first_of("\"") + 1;
    int m_end = block->value3.substr(m_start).find_first_of("\"")+1;

    if(m_start != std::string::npos && m_end != std::string::npos)
        key->mod_string = block->value3.substr(m_start, m_end-m_start);
    else
        key->mod_string = "";

    std::vector<an8_point3f> points;
    getPoints3f(&points, block);

    if(points.size() >= 3)
    {
        key->value = points[0];
        key->forward_vector = points[1];
        key->reverse_vector = points[2];
    }


    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c==' ')
        {
            key->frame_index = atoi(c_arg.c_str());
            break;
        }
        else
            c_arg += c;
    }

}

void getQKey(an8_qkey* key, an8_file_block* block)
{

    an8_file_block* c_block;

    std::string value = trim(block->value) + " ";

    int key_index = 0;

    std::string c_arg = "";

    int m_start = block->value3.find_first_of("\"") + 1;
    int m_end = block->value3.substr(m_start).find_first_of("\"")+1;

    if(m_start != std::string::npos && m_end != std::string::npos)
        key->mod_string = block->value3.substr(m_start, m_end-m_start);
    else
        key->mod_string = "";

    std::vector<an8_point4f> points;
    getPoints4f(&points, block);

    if(points.size() >= 1)
    {
        key->value = points[0];
    }


    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c==' ')
        {
            key->frame_index = atoi(c_arg.c_str());
            break;
        }
        else
            c_arg += c;
    }

}

void getBooleanKey(an8_booleankey* key, an8_file_block* block)
{

    an8_file_block* c_block;


    std::string value = trim(block->value) + " ";
    //cout << "DBG BOOLEAN: " << value << endl;

    int key_index = 0;

    std::string c_arg = "";

    int m_start = block->value3.find_first_of("\"") + 1;
    int m_end = block->value3.substr(m_start).find_first_of("\"")+1;

    if(m_start != std::string::npos && m_end != std::string::npos)
        key->mod_string = block->value3.substr(m_start, m_end-m_start);
    else
        key->mod_string = "";

    for(size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];

        if(c==' ')
        {
            switch(key_index)
            {
                case 0:
                    key->frame_index = atoi(c_arg.c_str());
                    break;
                case 1:
                    //cout << "debug bool = " << c_arg << endl;
                    key->value = atoi(c_arg.c_str()) == 0 ? false : true;
                    break;
            }
            c_arg.clear();
            key_index++;
        }
        else
            c_arg += c;
    }

}

void getTrack(an8_track* track, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("floatkey")==0)
        {
            //cout << "FLOAT_KEY" << endl;
            an8_floatkey key;
            getFloatKey(&key, c_block);
            //cout << "key frame = " << key.frame_index << endl;
            //cout << "key value = " << key.value << endl;
            //cout << "key mod = " << key.mod_string << endl;

            track->track_type = TRACK_TYPE_FLOAT;
            track->floatkey.push_back(key);
            //cout << "Float Key = " << c_block->value << endl;
            //named_object->name_block.name = c_block->obj_name;
        }
        else if(c_block->name.compare("pointkey")==0)
        {
            //cout << "POINT_KEY" << endl;
            an8_pointkey key;
            getPointKey(&key, c_block);
            //cout << "key frame = " << key.frame_index << endl;
            //cout << "key value = " << key.value.x << ", " << key.value.y << ", " << key.value.z << endl;
            //cout << "key forward = " << key.forward_vector.x << ", " << key.forward_vector.y << ", " << key.forward_vector.z << endl;
            //cout << "key reverse = " << key.reverse_vector.x << ", " << key.reverse_vector.y << ", " << key.reverse_vector.z << endl;
            //cout << "key mod = " << key.mod_string << endl;

            track->track_type = TRACK_TYPE_POINT;
            track->pointkey.push_back(key);
            //cout << "Float Key = " << c_block->value << endl;
            //named_object->name_block.name = c_block->obj_name;
        }
        else if(c_block->name.compare("qkey")==0)
        {
            //cout << "Q_KEY" << endl;
            an8_qkey key;
            getQKey(&key, c_block);
            //cout << "key frame = " << key.frame_index << endl;
            //cout << "key value = " << key.value.x << ", " << key.value.y << ", " << key.value.z << endl;
            //cout << "key mod = " << key.mod_string << endl;

            track->track_type = TRACK_TYPE_QUATERNION;
            track->qkey.push_back(key);
            //cout << "Float Key = " << c_block->value << endl;
            //named_object->name_block.name = c_block->obj_name;
        }
        else if(c_block->name.compare("booleankey")==0)
        {
            //cout << "BOOLEAN_KEY" << endl;
            an8_booleankey key;
            getBooleanKey(&key, c_block);
            //cout << "key frame = " << key.frame_index << endl;
            //cout << "key value = " << (key.value ? "true" : "false") << endl;
            //cout << "key mod = " << key.mod_string << endl;

            track->track_type = TRACK_TYPE_BOOLEAN;
            track->booleankey.push_back(key);
            //cout << "Float Key = " << c_block->value << endl;
            //named_object->name_block.name = c_block->obj_name;
        }
    }

}

void getJointAngle(an8_jointangle* jointangle, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    std::string ja_val3 = block->value3;

    int bn_start = ja_val3.find_first_of("\"") + 1;
    int bn_end = ja_val3.substr(bn_start).find_first_of("\"")+1;

    int axis_start = bn_end + ja_val3.substr(bn_end+1).find_first_of("\"")+2;
    int axis_end = axis_start + ja_val3.substr(axis_start).find_first_of("\"");

    jointangle->bone_name = ja_val3.substr(bn_start, bn_end-bn_start);
    jointangle->axis = ja_val3.substr(axis_start, axis_end-axis_start);

    //cout << "VAL3 = " << ja_val3 << endl;
    //cout << "bone name =[" << jointangle->bone_name << "]" << endl;
    //cout << "axis =[" << jointangle->axis << "]" << endl;


    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("track")==0)
        {
            //cout << "GET TRACK" << endl;
            getTrack(&jointangle->track, c_block);

            //named_object->name_block.name = c_block->obj_name;
        }
    }

}

void getSequence(an8_project* project, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("sequence")==0)
        {
            an8_sequence sequence;
            sequence.name = c_block->obj_name;

            #ifdef AN8_DEBUG
            //cout << "sequence_name = " << sequence.name << endl;
            #endif // AN8_DEBUG

            an8_file_block* c2_block;

            for(int n = 0; n < c_block->block.size(); n++)
            {
                c2_block = &c_block->block[n];
                if(c2_block->name.compare("figure")==0)
                {
                    sequence.figure_name = c2_block->obj_name;
                    //cout << "figure_name = " << sequence.figure_name << endl;

                }
                else if(c2_block->name.compare("frames")==0)
                {
                    sequence.num_frames = atoi(c2_block->value.c_str());
                    //cout << "frame_count = " << sequence.num_frames << endl;

                }
                else if(c2_block->name.compare("jointangle")==0)
                {
                    an8_jointangle jointangle;

                    getJointAngle(&jointangle, c2_block);

                    //jointangle.bone_name = c2_block->value3;
                    //cout << "jointangle_val3 = " << jointangle.bone_name << endl;


                    sequence.jointangle.push_back(jointangle);
                }
                else
                {
                    //cout << "data obj (" << c2_block->name << ")" << endl;
                }
            }

            project->sequences.push_back(sequence);

        }

    }

}

void getController(an8_controller* controller, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    controller->name = block->obj_name;

    //cout << "Controller Name: " << controller->name << endl;


    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("track")==0)
        {
            //cout << "GET TRACK" << endl;
            getTrack(&controller->track, c_block);

            //named_object->name_block.name = c_block->obj_name;
        }
    }

}

void getNamedSequence(an8_namedsequence* namedsequence, an8_file_block* block)
{

    an8_file_block* c_block;


    std::string value = trim(block->value) + " ";
    int key_index = 0;

    std::string c_arg = "";

    namedsequence->name = block->obj_name;

    //cout << "Named Sequence: " << namedsequence->name << endl;

    for(int i = 0; i < value.length(); i++)
    {
        std::string c = value.substr(i,1);

        if(c.compare(" ")==0)
        {
            namedsequence->frame_num = atoi(c_arg.c_str());
            //cout << "NS Frame Num: " << namedsequence->frame_num << endl;

            c_arg = "";
            key_index++;
        }
        else
            c_arg += c;
    }

}

void getElement(an8_element* element, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;

    std::string element_val3 = block->value3;

    int name_start = element_val3.find_first_of("\"") + 1;
    int name_end = element_val3.substr(name_start).find_first_of("\"")+1;

    element->name = element_val3.substr(name_start, name_end-name_start);

    if(block->name.compare("figureelement") == 0)
        element->element_type = ELEMENT_TYPE_FIGURE;
    else if(block->name.compare("objectelement") == 0)
        element->element_type = ELEMENT_TYPE_OBJECT;
    else if(block->name.compare("camera") == 0)
        element->element_type = ELEMENT_TYPE_CAMERA;
    else if(block->name.compare("light") == 0)
        element->element_type = ELEMENT_TYPE_LIGHT;
    else
        element->element_type = ELEMENT_TYPE_NULL;

    element->obj_name = "";
    switch(element->element_type)
    {
        case ELEMENT_TYPE_FIGURE:
        case ELEMENT_TYPE_OBJECT:
            int obj_start = name_end + element_val3.substr(name_end+1).find_first_of("\"")+2;
            int obj_end = obj_start + element_val3.substr(obj_start).find_first_of("\"");
            element->obj_name = element_val3.substr(obj_start, obj_end-obj_start);

            //cout << "DEBUG: " << element->name << ", " << element->obj_name << endl;
            break;
    }

    element->bound_target = "";
    element->cast_shadow = false;
    element->fov = 0;
    element->in_angle = 0;
    element->in_radius = 0;
    element->locked = false;
    element->max_samples = 0;
    element->min_samples = 0;
    element->monte_carlo = false;
    element->out_angle = 0;
    element->out_radius = 0;
    element->raytrace_shadow = false;
    element->receive_shadow = false;
    element->roll = false;
    element->scale = 1;
    element->soft_edges = false;
    element->soft_size = 0;
    element->visible = true;

    //cout << "VAL3 = " << element_val3 << endl;
    //cout << "element_name =[" << element->name << "]" << endl;
    //cout << "element_obj_name =[" << element->obj_name << "]" << endl;
    //cout << "element type = " << element->element_type << endl;


    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];

        if(c_block->name.compare("loc")==0)
        {
            std::vector<an8_point3f> points;
            getPoints3f(&points, c_block);

            if(points.size() > 0)
                element->loc = points[0];
            else
                std::cout << "Error getting element location" << std::endl;

            //cout << "GET Location: " << points[0].x << ", " << points[0].y << ", " << points[0].z << endl;
        }
        else if(c_block->name.compare("orientation")==0)
        {
            std::vector<an8_point4f> points;
            getPoints4f(&points, c_block);

            if(points.size() > 0)
                element->orientation = points[0];
            else
                std::cout << "Error getting element orientation" << std::endl;

            //cout << "GET Orientation: " << points[0].x << ", " << points[0].y << ", " << points[0].z << ", " << points[0].w << endl;

        }
        else if(c_block->name.compare("roll")==0)
        {
            element->roll = (atoi(c_block->value.c_str())==0) ? false : true;
            //cout << "GET roll: " << (element->roll ? "true" : "false") << endl;
        }
        else if(c_block->name.compare("facespath")==0)
        {
            element->orient_relative_to = ORIENT_RELATIVE_TO_FACESPATH;
            //cout << "GET relative orient: " << c_block->name << endl;
        }
        else if(c_block->name.compare("facestarget")==0)
        {
            element->orient_relative_to = ORIENT_RELATIVE_TO_FACESTARGET;
            //cout << "GET relative orient: " << c_block->name << endl;
        }
        else if(c_block->name.compare("orienttarget")==0)
        {
            element->orient_relative_to = ORIENT_RELATIVE_TO_ORIENTTARGET;
            //cout << "GET relative orient: " << c_block->name << endl;
        }
        else if(c_block->name.compare("boundtarget")==0)
        {
            element->bound_target = c_block->obj_name;
            //cout << "GET Bound Target: " << element->bound_target << endl;
        }
        else if(c_block->name.compare("scale")==0)
        {
            element->scale = atof(c_block->value.c_str());
            //cout << "GET scale: " << element->scale << endl;
        }
        else if(c_block->name.compare("locked")==0)
        {
            element->locked = atoi(c_block->value.c_str()) == 0 ? false : true;
            //cout << "GET locked: " << element->locked << endl;
        }
        else if(c_block->name.compare("controller")==0)
        {
            an8_controller controller;
            getController(&controller, c_block);
            element->controller.push_back(controller);
        }
        else if(c_block->name.compare("camera")==0 ||
                        c_block->name.compare("figureelement")==0 ||
                        c_block->name.compare("objectelement")==0 ||
                        c_block->name.compare("light")==0 ||
                        c_block->name.compare("null")==0)
        {
            //cout << "GET CHILD" << endl;
            an8_element child_element;
            getElement(&child_element, c_block);
            element->element.push_back(child_element);
        }
        else if(c_block->name.compare("namedsequence")==0)
        {
            an8_namedsequence namedsequence;
            getNamedSequence(&namedsequence, c_block);
            element->named_sequence.push_back(namedsequence);
        }
        else if(c_block->name.compare("fov")==0)
        {
            element->fov = atof(c_block->value.c_str());
            //cout << "FOV: " << element->fov << endl;
        }
        else if(c_block->name.compare("color")==0)
        {
            std::vector<an8_point3f> point;
            getPoints3f(&point, c_block);
            if(point.size() > 0)
            {
                element->color.r = (uint8_t)point[0].x;
                element->color.g = (uint8_t)point[0].y;
                element->color.b = (uint8_t)point[0].z;
            }
            //cout << "GET COLOR: " << (uint32_t)element->color.r << ", " << (uint32_t)element->color.g << ", " << (uint32_t)element->color.b << endl;
        }
        else if(c_block->name.compare("infinite")==0)
        {
            element->light_type = LIGHT_TYPE_INFINITE;
        }
        else if(c_block->name.compare("local")==0)
        {
            element->light_type = LIGHT_TYPE_LOCAL;
        }
        else if(c_block->name.compare("spotlight")==0)
        {
            element->light_type = LIGHT_TYPE_SPOT;
        }
        else if(c_block->name.compare("inradius")==0)
        {
            element->in_radius = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("outradius")==0)
        {
            element->out_radius = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("inangle")==0)
        {
            element->in_angle = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("outangle")==0)
        {
            element->out_angle = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("castshadow")==0)
        {
            element->cast_shadow = true;
        }
        else if(c_block->name.compare("raytraceshadow")==0)
        {
            element->raytrace_shadow = true;
        }
        else if(c_block->name.compare("soft")==0)
        {
            element->soft_edges = true;
        }
        else if(c_block->name.compare("softsize")==0)
        {
            element->soft_size = atof(c_block->value.c_str());
        }
        else if(c_block->name.compare("minsamples")==0)
        {
            element->min_samples = atoi(c_block->value.c_str());
        }
        else if(c_block->name.compare("maxsamples")==0)
        {
            element->max_samples = atoi(c_block->value.c_str());
        }
        else if(c_block->name.compare("montecarlo")==0)
        {
            element->monte_carlo = true;
        }
        else if(c_block->name.compare("visibility")==0)
        {
            element->visible = atoi(c_block->value.c_str()) == 0 ? false : true;
        }
        else if(c_block->name.compare("castshadow")==0)
        {
            element->cast_shadow = true;
        }
        else if(c_block->name.compare("receiveshadow")==0)
        {
            element->receive_shadow = true;
        }
        else
        {
            //cout << "element obj(" << c_block->name << ")" << endl;
        }
    }

    //cout << "DEBUG2: " << element->name << ", " << element->obj_name << endl;

}

void getScene(an8_project* project, an8_file_block* block)
{
    if(block->block.size() == 0)
        return;

    an8_file_block* c_block;
    for(int i = 0; i < block->block.size(); i++)
    {
        c_block = &block->block[i];
        if(c_block->name.compare("scene")==0)
        {
            an8_scene scene;
            scene.name = c_block->obj_name;

            #ifdef AN8_DEBUG
            //cout << "scene_name = " << scene.name << endl;
            #endif // AN8_DEBUG

            an8_file_block* c2_block;

            for(int n = 0; n < c_block->block.size(); n++)
            {
                c2_block = &c_block->block[n];
                if(c2_block->name.compare("frames")==0)
                {
                    scene.num_frames = atoi(c2_block->value.c_str());
                    //cout << "frame_count = " << scene.num_frames << endl;

                }
                else if(c2_block->name.compare("groundgrid")==0)
                {
                    scene.groundgrid = (atoi(c2_block->value.c_str()) == 0) ? false : true;
                    //cout << "groundgrid = " << (scene.groundgrid ? "true" : "false") << endl;
                }
                else if(c2_block->name.compare("shadowbias")==0)
                {
                    scene.shadowbias = atof(c2_block->value.c_str());
                    //cout << "shadowbias = " << scene.shadowbias << endl;
                }
                else if(c2_block->name.compare("background")==0)
                {
                    int c_index = 0;
                    std::string c_val = "";
                    std::string block_value = c2_block->value + " ";
                    for(int bkg_i = 0; bkg_i < block_value.length(); bkg_i++)
                    {
                        std::string c = block_value.substr(bkg_i, 1);
                        if(c.compare(" ")==0)
                        {
                            switch(c_index)
                            {
                                case 0: scene.background.r = atoi(c_val.c_str()); break;
                                case 1: scene.background.g = atoi(c_val.c_str()); break;
                                case 2: scene.background.b = atoi(c_val.c_str()); break;
                            }
                            c_index++;
                            c_val = "";
                        }
                        else
                            c_val += c;
                    }
                    //cout << "bkg = " << (uint32_t)scene.background.r << ", " << (uint32_t)scene.background.g << ", " << (uint32_t)scene.background.b << endl;
                }
                else if(c2_block->name.compare("image")==0)
                {
                    scene.image.filename = str_replace(str_replace(c2_block->value3, "\"", ""), "\\\\", "\\");
                    if(c2_block->block.size()>0)
                    {
                        if(c2_block->block[0].name.compare("panorama")==0)
                        {
                            scene.image.image_type = IMAGE_TYPE_PANORAMA;
                            an8_file_block* panorama_block = & c2_block->block[0];
                            // need to come back here eventually
                        }
                    }

                    //cout << "image = " << scene.image.filename << endl;
                }
                else if(c2_block->name.compare("camera")==0 ||
                        c2_block->name.compare("figureelement")==0 ||
                        c2_block->name.compare("objectelement")==0 ||
                        c2_block->name.compare("light")==0 ||
                        c2_block->name.compare("null")==0)
                {
                    an8_element element;
                    getElement(&element, c2_block);
                    scene.elements.push_back(element);
                }
                else
                {
                    //cout << "data obj (" << c2_block->name << ")" << endl;
                }
            }

            project->scenes.push_back(scene);

        }

    }

}


void getEnvironment(an8_project* project, an8_file_block* block)
{
    if(!block || block->block.size() == 0)
        return;

    for(int i = 0; i < block->block.size(); i++)
    {
        an8_file_block* c_block = &block->block[i];
        if(c_block->name.compare("environment")==0)
        {
            for(int j = 0; j < c_block->block.size(); j++)
            {
                if(c_block->block[j].name.compare("framerate")==0)
                    project->environment.framerate = atoi(c_block->block[j].value.c_str());
            }
            break;
        }
    }
}


int an8_fileExists(std::string tgt_file)
{
    std::ifstream infile(tgt_file.c_str());
    bool fx = infile.good();
    infile.close();
    return (int)fx;
}


std::string an8_fileReadLine(SDL_RWops* f_stream, bool* rc_eof)
{
    std::string rline = "";
    unsigned char buf[5];
    if(SDL_RWread(f_stream, buf, 1, 1)==0)
    {
        *rc_eof = true;
        return "";
    }
    while(buf[0]!='\0' && buf[0]!='\n' && buf[0]!='\r')
    {
        rline.append(1,buf[0]);
        if(SDL_RWread(f_stream, buf, 1, 1)==0)
        {
            *rc_eof = true;
            break;
        }
    }
    if(buf[0]=='\r')
        SDL_RWread(f_stream, buf, 1, 1);

    return rline;
}


an8_project loadAN8(std::string an8_project_file)
{
    an8_project project;

    project.exists = false;

    if(!an8_fileExists(an8_project_file))
		return project;

	project.exists = true;

    project.environment.framerate = 25;

    int an8_file_scope = 0;
    std::string an8_file_content;

    // Read File in large chunks instead of one byte (and one string) at a time
    SDL_RWops* rw_file = SDL_RWFromFile(an8_project_file.c_str(), "r");

    if(rw_file)
    {
        char read_buf[65536];
        size_t nread = 0;
        while((nread = SDL_RWread(rw_file, read_buf, 1, sizeof(read_buf))) > 0)
            an8_file_content.append(read_buf, nread);

        SDL_RWclose(rw_file);
    }
    // End Read File


    int curly_scope = 0;
    std::string token;
    an8_file_block block;
    block.name = "AN8_PROJECT";
    block.value = "AN8_PROJECT";
    block.parent = NULL;
    an8_file_block* c_block = &block;

    std::vector<int> block_index;

    an8_header header;

    std::stack<std::string> value2_stack;
    std::string value2 = "";
    std::string value3 = "";

    const int content_length = (int)an8_file_content.length();
    token.reserve(256);
    value2.reserve(1024);

    for(int i = 0; i < content_length; i++)
    {
        char c = an8_file_content[i];

        if(c=='\n' || c=='\r')
            continue;
        else if(c=='\"')
        {
            size_t close_pos = an8_file_content.find('\"', (size_t)i+1);
            if(close_pos == std::string::npos)
                close_pos = (size_t)content_length;
            std::string value = an8_file_content.substr(i+1, close_pos - (i+1));
            c_block->obj_name = value;
            i = (int)close_pos;
            c_block->value3 += "\"" + value + "\" ";
            continue;
        }
        else if(c=='/' && i+1 < content_length && an8_file_content[i+1]=='*')
        {
            size_t end_pos = an8_file_content.find("*/", (size_t)i+2);
            if(end_pos == std::string::npos)
                i = content_length-1;
            else
                i = (int)end_pos + 1;
            continue;
        }
        else if(c=='{')
        {
            value2_stack.push(value2);
            value2 = "";

            if(c_block->value.compare("")==0)
                c_block->value = token;

            an8_file_block b;
            b.name = trim(token);
            b.start_index = i+1;
            b.parent = c_block;

            c_block->block.push_back(b);

            int new_index = c_block->block.size()-1;
            block_index.push_back(new_index);

            c_block = &c_block->block[new_index];

            token = "";
            curly_scope++;
        }
        else if(c=='}')
        {
            c_block->value = trim(token);

            block_index.pop_back();

            c_block = &block;

            for(int bi = 0; bi < block_index.size(); bi++)
                c_block = &c_block->block[block_index[bi]];


            token = "";
            curly_scope--;


            if(value2_stack.size()>0)
            {
                c_block->value2 = value2_stack.top();
                value2_stack.pop();
            }
            else
                c_block->value2 = value2;

            value2 = "";
        }
        else
        {
            token += c;
            value2 += c;
        }

    }

    getHeader(&project, &block);
    getEnvironment(&project, &block);
    getObject(&project, &block);
    getFigure(&project, &block);
    getSequence(&project, &block);
    getScene(&project, &block);
    return project;

}


}



//irrlicht loader
#ifdef AN8_IRRLICHT
namespace an8
{
using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

bool getAN8Figure(an8::an8_project* p, std::string figure_name, an8::an8_figure* figure)
{
    for(int i = 0; i < p->figures.size(); i++)
    {
        if(p->figures[i].name.compare(figure_name)==0)
        {
            *figure = p->figures[i];
            return true;
        }
    }
    return false;
}

bool getAN8Object(an8::an8_project* p, std::string obj_name, an8::an8_object* obj)
{
    for(int i = 0; i < p->objects.size(); i++)
    {
        if(p->objects[i].name.compare(obj_name)==0)
        {
            *obj = p->objects[i];
            return true;
        }
    }
    return false;
}

static const an8_figure* an8_find_figure(const an8::an8_project* p, const std::string& figure_name)
{
    for(int i = 0; i < (int)p->figures.size(); i++)
    {
        if(p->figures[i].name.compare(figure_name)==0)
            return &p->figures[i];
    }
    return NULL;
}

static const an8_object* an8_find_object(const an8::an8_project* p, const std::string& obj_name)
{
    for(int i = 0; i < (int)p->objects.size(); i++)
    {
        if(p->objects[i].name.compare(obj_name)==0)
            return &p->objects[i];
    }
    return NULL;
}


//----------------------------------------------------------------------------
// Quaternion / matrix helpers
//
// Anim8or and Irrlicht use coordinate systems with opposite handedness.
// To avoid a mirror image, the X axis is negated for all positions.  A
// reflection on X changes a rotation quaternion (x,y,z,w) into (x,-y,-z,w).
// Anim8or's rotation quaternions are standard (x,y,z,w) quaternions.
// an8_quat_matrix() builds the same rotation matrix as
// irr::core::quaternion::getMatrix(), that is, matrix.transformVect(v)
// rotates v by the quaternion.
//----------------------------------------------------------------------------

struct an8_quat
{
    double x, y, z, w;
};

static an8_quat an8_quat_identity()
{
    an8_quat q = {0.0, 0.0, 0.0, 1.0};
    return q;
}

static an8_quat an8_quat_from_point4f(const an8_point4f& p)
{
    an8_quat q = {p.x, p.y, p.z, p.w};
    // A zero quaternion in the file means "no rotation"
    if(q.x==0.0 && q.y==0.0 && q.z==0.0 && q.w==0.0)
        q = an8_quat_identity();
    return q;
}

// Hamilton product: rotation(a*b) = rotation(a) then rotation(b) for column vectors
static an8_quat an8_quat_mul(const an8_quat& a, const an8_quat& b)
{
    an8_quat r;
    r.x = a.w*b.x + a.x*b.w + a.y*b.z - a.z*b.y;
    r.y = a.w*b.y - a.x*b.z + a.y*b.w + a.z*b.x;
    r.z = a.w*b.z + a.x*b.y - a.y*b.x + a.z*b.w;
    r.w = a.w*b.w - a.x*b.x - a.y*b.y - a.z*b.z;
    return r;
}

static an8_quat an8_quat_conjugate(const an8_quat& q)
{
    an8_quat r = {-q.x, -q.y, -q.z, q.w};
    return r;
}

// Rotation in the mirrored (X negated) space
static an8_quat an8_quat_mirror(const an8_quat& q)
{
    an8_quat r = {q.x, -q.y, -q.z, q.w};
    return r;
}

static an8_quat an8_quat_from_axis_angle(char axis, double degrees)
{
    if(degrees == 0.0)
        return an8_quat_identity();

    double a = degrees * core::DEGTORAD * 0.5;
    double s = sin(a);
    double c = cos(a);
    an8_quat q = {0.0, 0.0, 0.0, c};
    if(axis=='X') q.x = s;
    else if(axis=='Y') q.y = s;
    else if(axis=='Z') q.z = s;
    return q;
}

static core::matrix4 an8_quat_matrix(const an8_quat& q)
{
    const double x = q.x, y = q.y, z = q.z, w = q.w;
    core::matrix4 m;
    m[0]  = (irr::f32)(1.0 - 2.0*(y*y + z*z));
    m[1]  = (irr::f32)(2.0*(x*y + z*w));
    m[2]  = (irr::f32)(2.0*(x*z - y*w));
    m[3]  = 0.0f;
    m[4]  = (irr::f32)(2.0*(x*y - z*w));
    m[5]  = (irr::f32)(1.0 - 2.0*(x*x + z*z));
    m[6]  = (irr::f32)(2.0*(z*y + x*w));
    m[7]  = 0.0f;
    m[8]  = (irr::f32)(2.0*(x*z + y*w));
    m[9]  = (irr::f32)(2.0*(z*y - x*w));
    m[10] = (irr::f32)(1.0 - 2.0*(x*x + y*y));
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    return m;
}

// Translation * Rotation: rotates around the origin, then translates
static core::matrix4 an8_trs_matrix(const an8_point4f& orientation, const core::vector3df& translation)
{
    core::matrix4 m = an8_quat_matrix(an8_quat_from_point4f(orientation));
    m.setTranslation(translation);
    return m;
}

static core::matrix4 an8_quat_trs_matrix(const an8_quat& orientation, const core::vector3df& translation)
{
    core::matrix4 m = an8_quat_matrix(orientation);
    m.setTranslation(translation);
    return m;
}


//----------------------------------------------------------------------------
// Loader data
//----------------------------------------------------------------------------

struct an8_mesh_record
{
    std::string mesh_name;
    scene::SSkinMeshBuffer* buffer;
    int buffer_id;
    std::vector<int> point_index; // buffer vertex -> index in an8_mesh::points
};

struct an8_nobj_record
{
    int owner_joint;
    const an8_namedobject* nobj;
    std::vector<an8_mesh_record> meshes;
};

struct an8_joint_record
{
    scene::ISkinnedMesh::SJoint* joint;
    const an8_bone* bone;
    int parent_index;
    core::matrix4 rest_local;
    core::matrix4 rest_global;
    core::matrix4 rest_inv;
};


static double rc_Interpolate(double min_a, double max_a, double mid_a, double min_b, double max_b)
{
    if(max_a == min_a)
        return min_b;
    return ( (mid_a-min_a)/(max_a-min_a)) * (max_b-min_b) + min_b;
}


//----------------------------------------------------------------------------
// Mesh buffer creation
//
// The vertices are stored in the figure's bind (rest) space.  Irrlicht skins a
// vertex as: sum(weight * GlobalAnimated * Inverse(GlobalRest) * vertex).
//----------------------------------------------------------------------------

scene::SSkinMeshBuffer* an8_build_mesh_buffer(scene::ISkinnedMesh* AnimatedMesh, const an8_mesh* mesh, an8_base nobj_base, double nobj_scale, const core::matrix4& joint_rest, std::vector<int>* point_index_out)
{
    scene::SSkinMeshBuffer* meshBuffer = NULL;

    core::array<video::S3DVertex> vertices;
    core::array<irr::u16> indices;

    //-----Set Material------
    an8_material a_mat = mesh->material;
    an8_surface_property a_prop;

    a_prop = a_mat.surface.ambient;
    irr::video::SColor ambient = irr::video::SColor(255, a_prop.color.r, a_prop.color.g, a_prop.color.b);

    a_prop = a_mat.surface.diffuse;
    irr::video::SColor diffuse = irr::video::SColor(255, a_prop.color.r, a_prop.color.g, a_prop.color.b);

    a_prop = a_mat.surface.specular;
    irr::video::SColor specular = irr::video::SColor(255, a_prop.color.r, a_prop.color.g, a_prop.color.b);

    irr::video::SColor emissive(0);
    irr::video::SColor vert_color = diffuse;

    if(a_mat.surface.diffuse.texturename.compare("")!=0)
        vert_color.set(255,255,255,255);

    //-----Object view transform and figure (named object) transform-----
    // All transforms are built in the mirrored (X negated) space, the same
    // space as the joint rest matrices and the stored vertex positions.
    an8_quat mesh_orient = an8_quat_mirror(an8_quat_from_point4f(mesh->base.orientation));
    core::vector3df mesh_origin((irr::f32)(-mesh->base.origin.x), (irr::f32)mesh->base.origin.y, (irr::f32)mesh->base.origin.z);
    core::matrix4 mesh_matrix = an8_quat_trs_matrix(mesh_orient, mesh_origin);

    core::vector3df nobj_origin((irr::f32)(-nobj_base.origin.x), (irr::f32)nobj_base.origin.y, (irr::f32)nobj_base.origin.z);
    core::matrix4 nobj_matrix = an8_quat_trs_matrix(an8_quat_mirror(an8_quat_from_point4f(nobj_base.orientation)), nobj_origin);
    if(nobj_scale != 1.0 && nobj_scale != 0.0)
    {
        core::matrix4 scale_matrix;
        scale_matrix.setScale((irr::f32)nobj_scale);
        nobj_matrix = nobj_matrix * scale_matrix;
    }

    // apply mesh transform first, then scale and named object transform,
    // then place the object in the figure at the owner bone's rest pose
    core::matrix4 transform_matrix = joint_rest * nobj_matrix * mesh_matrix;

    an8::an8_point3f default_normal;
    default_normal.x = 0;
    default_normal.y = 0;
    default_normal.z = 0;

    an8::an8_uv default_texture;
    default_texture.u = 0;
    default_texture.v = 0;

    for(int i = 0; i < (int)mesh->faces.size(); i++)
    {
        an8::an8_facedata face = mesh->faces[i];

        int vbuffer_start_index = (int)vertices.size();

        for(int point_index = 0; point_index < face.num_points && point_index < (int)face.point_data.size(); point_index++)
        {
            int pi = face.point_data[point_index].point_index;
            if(pi < 0 || pi >= (int)mesh->points.size())
                continue;

            an8::an8_point3f point = mesh->points[pi];

            int normal_index = face.point_data[point_index].normal_index;
            an8::an8_point3f normal = default_normal;

            if(normal_index >= 0 && normal_index < (int)mesh->normals.size())
                normal = mesh->normals[normal_index];

            int texture_index = face.point_data[point_index].texture_index;
            an8::an8_uv texture = default_texture;

            if(texture_index >= 0 && texture_index < (int)mesh->texcoords.size())
                texture = mesh->texcoords[texture_index];

            video::S3DVertex v;
            v.Pos.set((irr::f32)(-point.x), (irr::f32)point.y, (irr::f32)point.z);
            transform_matrix.transformVect(v.Pos);

            v.Normal.set((irr::f32)(-normal.x), (irr::f32)normal.y, (irr::f32)normal.z);
            transform_matrix.rotateVect(v.Normal);
            if(v.Normal.getLengthSQ() > 0.0f)
                v.Normal.normalize();

            // Anim8or's texture V axis is flipped compared to Irrlicht
            v.TCoords.set((irr::f32)texture.u, (irr::f32)(1.0 - texture.v));
            v.Color.set(vert_color.color);

            vertices.push_back(v);
            point_index_out->push_back(pi);

            // On the fly triangulation (triangle fan)
            if(point_index >= 2)
            {
                int vbuffer_index = vbuffer_start_index + point_index;

                // The X mirror reverses the triangle orientation, so the file's
                // original winding now points the front face out in Irrlicht.
                indices.push_back((irr::u16)vbuffer_start_index);
                indices.push_back((irr::u16)(vbuffer_index-1));
                indices.push_back((irr::u16)vbuffer_index);
            }
        }
    }

    if(indices.size() == 0 || vertices.size() > 65535)
        return NULL;

    // Only add the buffer once we know it has geometry
    meshBuffer = AnimatedMesh->addMeshBuffer();

    meshBuffer->Vertices_Standard.set_used(vertices.size());
    for(int i = 0; i < (int)vertices.size(); i++)
        meshBuffer->Vertices_Standard[i] = vertices[i];

    meshBuffer->Indices.set_used(indices.size());
    for(int i = 0; i < (int)indices.size(); i++)
        meshBuffer->Indices[i] = indices[i];

    meshBuffer->getMaterial().Shininess = ( (a_mat.surface.specular.factor) == 0 ? 0 : 128 - (a_mat.surface.specular.factor * 100) );
    meshBuffer->getMaterial().AmbientColor = ambient;
    meshBuffer->getMaterial().DiffuseColor = diffuse;
    meshBuffer->getMaterial().EmissiveColor = emissive;
    meshBuffer->getMaterial().SpecularColor = specular;

    return meshBuffer;
}


//----------------------------------------------------------------------------
// Skeleton
//----------------------------------------------------------------------------

static void an8_build_bone_tree(const an8_project* p, scene::ISkinnedMesh* AnimatedMesh, scene::ISkinnedMesh::SJoint* parent_joint,
                                const an8_bone& bone, const an8_bone* parent_bone, int parent_index,
                                std::vector<an8_joint_record>& joints, std::vector<an8_nobj_record>& nobjs)
{
    scene::ISkinnedMesh::SJoint* joint = AnimatedMesh->addJoint(parent_joint);
    joint->Name = bone.name.c_str();

    // A child bone's origin sits at the tip (end) of its parent bone.
    // The root bone is an exception: its length does not move its children.
    core::vector3df local_pos(0, 0, 0);
    if(parent_bone && parent_index != 0)
        local_pos.set(0, (irr::f32)parent_bone->length, 0);

    an8_quat rest_q = an8_quat_mirror(an8_quat_from_point4f(bone.orientation));

    // Rest local transform: translate to the parent tip, then rotate
    core::matrix4 rest_local = an8_quat_matrix(rest_q);
    rest_local.setTranslation(local_pos);

    joint->LocalMatrix = rest_local;
    if(parent_index >= 0)
        joint->GlobalMatrix = joints[parent_index].rest_global * rest_local;
    else
        joint->GlobalMatrix = rest_local;

    // For keyed joints Irrlicht rebuilds LocalAnimatedMatrix from
    // Animatedrotation/Animatedposition.  Irrlicht 1.8 applies the inverse of the
    // stored quaternion, so the conjugate has to be stored to get the rotation.
    an8_quat rest_key_q = an8_quat_conjugate(rest_q);
    joint->Animatedposition = local_pos;
    joint->Animatedscale = core::vector3df(1, 1, 1);
    joint->Animatedrotation.set((irr::f32)rest_key_q.x, (irr::f32)rest_key_q.y, (irr::f32)rest_key_q.z, (irr::f32)rest_key_q.w);

    int joint_index = (int)joints.size();

    an8_joint_record rec;
    rec.joint = joint;
    rec.bone = &bone;
    rec.parent_index = parent_index;
    rec.rest_local = rest_local;
    rec.rest_global = joint->GlobalMatrix;
    rec.rest_inv = rec.rest_global;
    rec.rest_inv.makeInverse();
    joints.push_back(rec);

    // Meshes attached to this bone
    for(int c = 0; c < (int)bone.component.size(); c++)
    {
        if(bone.component[c].type != AN8_COMPONENT_TYPE_NAMEDOBJECT)
            continue;

        const an8_namedobject& nobj = bone.component[c].named_object;

        const an8_object* obj = an8_find_object(p, nobj.name);
        if(!obj)
            continue;

        an8_nobj_record nrec;
        nrec.owner_joint = joint_index;
        nrec.nobj = &nobj;

        for(int oc = 0; oc < (int)obj->component.size(); oc++)
        {
            if(obj->component[oc].type != AN8_COMPONENT_TYPE_MESH)
                continue;

            an8_mesh_record mrec;
            mrec.mesh_name = obj->component[oc].mesh.name;
            mrec.buffer_id = -1;
            mrec.buffer = an8_build_mesh_buffer(AnimatedMesh, &obj->component[oc].mesh, nobj.base, nobj.scale, joint->GlobalMatrix, &mrec.point_index);
            if(mrec.buffer)
            {
                mrec.buffer_id = (int)AnimatedMesh->getMeshBufferCount() - 1;
                nrec.meshes.push_back(mrec);
            }
        }

        if(nrec.meshes.size() > 0)
            nobjs.push_back(nrec);
    }

    // Child bones
    for(int b = 0; b < (int)bone.bone.size(); b++)
    {
        an8_build_bone_tree(p, AnimatedMesh, joint, bone.bone[b], &bone, joint_index, joints, nobjs);
    }
}


//----------------------------------------------------------------------------
// Weights
//----------------------------------------------------------------------------

static const an8_meshWeights* an8_find_mesh_weights(const an8_namedobject& nobj, const std::string& mesh_name)
{
    for(int i = 0; i < (int)nobj.meshWeights.size(); i++)
    {
        if(nobj.meshWeights[i].name.compare(mesh_name)==0)
            return &nobj.meshWeights[i];
    }
    return NULL;
}

// Automatic (bone influence capsule) weight, used by figures without weighted
// paint data
static double an8_capsule_weight(const an8_joint_record& jr, const core::vector3df& v_bind)
{
    const an8_influence& inf = jr.bone->influence;

    if(jr.bone->length <= 0.0)
        return 0.0;
    if(inf.inRadius0 <= 0.0 && inf.outRadius0 <= 0.0 && inf.inRadius1 <= 0.0 && inf.outRadius1 <= 0.0)
        return 0.0;

    // Vertex in bone local space (bone origin at 0, bone along +Y)
    core::vector3df v_out = v_bind;
    jr.rest_inv.transformVect(v_out);

    double center0 = inf.center0;
    double inRadius0 = inf.inRadius0;
    double outRadius0 = inf.outRadius0;
    double center1 = inf.center1;
    double inRadius1 = inf.inRadius1;
    double outRadius1 = inf.outRadius1;

    double c0_y = jr.bone->length * center0;
    double c1_y = jr.bone->length * center1;

    double dist_from_center = 0;
    double weight = 0;

    if( v_out.Y < c0_y )
    {
        double dx = v_out.X;
        double dy = v_out.Y - c0_y;
        double dz = v_out.Z;
        dist_from_center = sqrt(dx*dx + dy*dy + dz*dz);
        if(dist_from_center > outRadius0)
            weight = 0;
        else if(dist_from_center <= inRadius0)
            weight = 1;
        else
            weight = rc_Interpolate( inRadius0, outRadius0, dist_from_center, 1, 0);
    }
    else if( v_out.Y > c1_y )
    {
        double dx = v_out.X;
        double dy = v_out.Y - c1_y;
        double dz = v_out.Z;
        dist_from_center = sqrt(dx*dx + dy*dy + dz*dz);
        if(dist_from_center > outRadius1)
            weight = 0;
        else if(dist_from_center <= inRadius1)
            weight = 1;
        else
            weight = rc_Interpolate( inRadius1, outRadius1, dist_from_center, 1, 0);
    }
    else
    {
        double dx = v_out.X;
        double dz = v_out.Z;
        dist_from_center = sqrt(dx*dx + dz*dz);

        double inRadius2 = rc_Interpolate( c0_y, c1_y, v_out.Y, inRadius0, inRadius1);
        double outRadius2 = rc_Interpolate( c0_y, c1_y, v_out.Y, outRadius0, outRadius1);

        if(dist_from_center > outRadius2)
            weight = 0;
        else if(dist_from_center <= inRadius2)
            weight = 1;
        else
            weight = rc_Interpolate( inRadius2, outRadius2, dist_from_center, 1, 0);
    }

    return weight;
}

// Weight above this value is made 1.0 and all other weights of the point are dropped
static const double AN8_HARD_WEIGHT_THRESHOLD = 0.9;

static void an8_apply_weights(const an8_project* p, scene::ISkinnedMesh* AnimatedMesh, const an8_figure* figure,
                              std::vector<an8_joint_record>& joints, std::vector<an8_nobj_record>& nobjs)
{
    (void)p;

    std::vector<int> w_joint;
    std::vector<double> w_value;

    for(int n = 0; n < (int)nobjs.size(); n++)
    {
        an8_nobj_record& nr = nobjs[n];
        const an8_namedobject& nobj = *nr.nobj;
        const int wb_count = (int)nobj.weightedBy.size();

        // Find the joint of each weightedBy bone once
        std::vector<int> wb_joint(wb_count, -1);
        for(int wb = 0; wb < wb_count; wb++)
        {
            const std::string& bone_name = nobj.weightedBy[wb].bone_name;
            for(int j = 0; j < (int)joints.size(); j++)
            {
                if(joints[j].bone->name.compare(bone_name)==0)
                {
                    wb_joint[wb] = j;
                    break;
                }
            }
        }

        std::vector<double> w_strength(wb_count, 0.0);
        w_joint.reserve(wb_count);
        w_value.reserve(wb_count);

        for(int m = 0; m < (int)nr.meshes.size(); m++)
        {
            an8_mesh_record& mr = nr.meshes[m];
            int buffer_id = mr.buffer_id;
            if(buffer_id < 0 || buffer_id >= (int)AnimatedMesh->getMeshBufferCount())
                continue;

            scene::SSkinMeshBuffer* buffer = (scene::SSkinMeshBuffer*)AnimatedMesh->getMeshBuffer(buffer_id);
            const an8_meshWeights* mw = an8_find_mesh_weights(nobj, mr.mesh_name);
            const bool use_capsule = (!mw && !figure->useWeights);
            const int vertex_count = (int)buffer->Vertices_Standard.size();

            for(int v = 0; v < vertex_count; v++)
            {
                int pi = (v < (int)mr.point_index.size()) ? mr.point_index[v] : -1;

                w_joint.clear();
                w_value.clear();

                if(mw)
                {
                    for(int wb = 0; wb < wb_count; wb++)
                        w_strength[wb] = 0.0;

                    if(pi >= 0 && pi < (int)mw->vertexWeight.size())
                    {
                        const an8_vertexWeight& vw = mw->vertexWeight[pi];
                        for(int k = 0; k < (int)vw.boneWeight.size(); k++)
                        {
                            int bi = (int)vw.boneWeight[k].bone_index;
                            if(bi >= 0 && bi < wb_count)
                                w_strength[bi] += vw.boneWeight[k].weight;
                        }
                    }

                    for(int wb = 0; wb < wb_count; wb++)
                    {
                        int joint_index = wb_joint[wb];
                        if(joint_index < 0 || w_strength[wb] <= 0.0)
                            continue;
                        w_joint.push_back(joint_index);
                        w_value.push_back(w_strength[wb]);
                    }
                }
                else if(use_capsule)
                {
                    const core::vector3df& pos = buffer->Vertices_Standard[v].Pos;
                    for(int wb = 0; wb < wb_count; wb++)
                    {
                        int joint_index = wb_joint[wb];
                        if(joint_index < 0)
                            continue;
                        double strength = an8_capsule_weight(joints[joint_index], pos);
                        if(strength <= 0.0)
                            continue;
                        w_joint.push_back(joint_index);
                        w_value.push_back(strength);
                    }
                }

                // A weight above the threshold makes the point rigid: that weight
                // becomes 1.0 and the small weights of the other bones are dropped.
                bool hard = false;
                for(size_t k = 0; k < w_value.size(); k++)
                {
                    if(w_value[k] > AN8_HARD_WEIGHT_THRESHOLD)
                    {
                        hard = true;
                        break;
                    }
                }

                if(w_joint.empty())
                {
                    // Unweighted vertex: move it with the bone that owns the mesh.
                    scene::ISkinnedMesh::SWeight* vert_weight = AnimatedMesh->addWeight(joints[nr.owner_joint].joint);
                    vert_weight->buffer_id = (irr::u16)buffer_id;
                    vert_weight->vertex_id = (irr::u32)v;
                    vert_weight->strength = 1.0f;
                    continue;
                }

                for(size_t k = 0; k < w_joint.size(); k++)
                {
                    double strength = w_value[k];
                    if(hard)
                    {
                        if(strength <= AN8_HARD_WEIGHT_THRESHOLD)
                            continue;
                        strength = 1.0;
                    }

                    scene::ISkinnedMesh::SWeight* vert_weight = AnimatedMesh->addWeight(joints[w_joint[k]].joint);
                    vert_weight->buffer_id = (irr::u16)buffer_id;
                    vert_weight->vertex_id = (irr::u32)v;
                    vert_weight->strength = (irr::f32)strength;
                }
            }
        }
    }
}


//----------------------------------------------------------------------------
// Animation keys
//----------------------------------------------------------------------------

// hint is the current key segment.  Frames are sampled in order, so the
// search only moves forward.
static double an8_track_value(const std::vector<an8_floatkey>& keys, int frame, size_t& hint)
{
    if(keys.empty())
        return 0.0;
    if(frame <= (int)keys.front().frame_index)
        return keys.front().value;

    while(hint + 1 < keys.size() && frame > (int)keys[hint+1].frame_index)
        ++hint;

    if(hint + 1 >= keys.size())
        return keys.back().value;

    int f0 = (int)keys[hint].frame_index;
    int f1 = (int)keys[hint+1].frame_index;
    if(f1 == f0)
        return keys[hint+1].value;
    double t = (double)(frame - f0) / (double)(f1 - f0);
    return keys[hint].value + (keys[hint+1].value - keys[hint].value) * t;
}

static void an8_sort_keys(std::vector<an8_floatkey>& keys)
{
    for(size_t i = 1; i < keys.size(); i++)
    {
        an8_floatkey k = keys[i];
        size_t j = i;
        while(j > 0 && keys[j-1].frame_index > k.frame_index)
        {
            keys[j] = keys[j-1];
            j--;
        }
        keys[j] = k;
    }
}

// Adds the scene's figureelement joint controllers as Irrlicht rotation keys.
static void an8_addKeys(const an8_project* p, scene::ISkinnedMesh* AnimatedMesh, int scene_index, int element_index,
                        std::vector<an8_joint_record>& joints)
{
    if(scene_index < 0 || scene_index >= (int)p->scenes.size())
        return;

    const an8_element* element = &p->scenes[scene_index].elements[element_index];

    if(element->element_type != ELEMENT_TYPE_FIGURE)
        return;

    for(int j = 0; j < (int)joints.size(); j++)
    {
        const an8_bone& bone = *joints[j].bone;

        std::vector<an8_floatkey> keys[3];
        bool has_controller = false;

        for(int c = 0; c < (int)element->controller.size(); c++)
        {
            const an8_controller& ctrl = element->controller[c];

            if(ctrl.name.size() < 9 || ctrl.name.compare(0, 6, "joint.") != 0)
                continue;

            // controller name is "joint.<bone name>-<axis>"
            std::string rest = ctrl.name.substr(6);
            char axis = rest[rest.size()-1];
            std::string cbone = rest.substr(0, rest.size()-2);

            if(cbone.compare(bone.name) != 0)
                continue;

            has_controller = true;

            int axis_index = -1;
            if(axis == 'X' || axis == 'x') axis_index = 0;
            else if(axis == 'Y' || axis == 'y') axis_index = 1;
            else if(axis == 'Z' || axis == 'z') axis_index = 2;
            if(axis_index < 0)
                continue;

            for(int k = 0; k < (int)ctrl.track.floatkey.size(); k++)
                keys[axis_index].push_back(ctrl.track.floatkey[k]);
            an8_sort_keys(keys[axis_index]);
        }

        if(!has_controller)
            continue;

        // All frames where any of the three axis tracks has a key
        std::vector<int> frames;
        for(int a = 0; a < 3; a++)
            for(int k = 0; k < (int)keys[a].size(); k++)
                frames.push_back((int)keys[a][k].frame_index);

        if(frames.empty())
            frames.push_back(0);

        // sort + unique
        for(size_t i = 1; i < frames.size(); i++)
        {
            int f = frames[i];
            size_t q = i;
            while(q > 0 && frames[q-1] > f)
            {
                frames[q] = frames[q-1];
                q--;
            }
            frames[q] = f;
        }
        std::vector<int> unique_frames;
        for(size_t i = 0; i < frames.size(); i++)
            if(unique_frames.empty() || unique_frames.back() != frames[i])
                unique_frames.push_back(frames[i]);

        // Anim8or interpolates the X, Y and Z angles separately.  Sample every
        // frame so Irrlicht follows the same per-axis motion between keys
        // (Irrlicht would otherwise slerp the combined rotation between keys).
        int last_frame = unique_frames.back();

        an8_quat rest_q = an8_quat_mirror(an8_quat_from_point4f(bone.orientation));

        size_t track_pos[3] = {0, 0, 0};

        for(int frame = 0; frame <= last_frame; frame++)
        {
            double ax = an8_track_value(keys[0], frame, track_pos[0]);
            double ay = an8_track_value(keys[1], frame, track_pos[1]);
            double az = an8_track_value(keys[2], frame, track_pos[2]);

            // Anim8or rotates around the bone's local X, Y then Z axes
            an8_quat dof = an8_quat_mul(an8_quat_mul(an8_quat_from_axis_angle('X', ax),
                                                     an8_quat_from_axis_angle('Y', ay)),
                                        an8_quat_from_axis_angle('Z', az));
            dof = an8_quat_mirror(dof);
            an8_quat desired = an8_quat_mul(rest_q, dof);

            // Irrlicht 1.8 applies the inverse of a rotation key
            an8_quat key_q = an8_quat_conjugate(desired);

            scene::ISkinnedMesh::SRotationKey* rkey = AnimatedMesh->addRotationKey(joints[j].joint);
            rkey->frame = (irr::f32)frame;
            rkey->rotation.set((irr::f32)key_q.x, (irr::f32)key_q.y, (irr::f32)key_q.z, (irr::f32)key_q.w);
        }
    }

    // Figure level position and scale controllers are applied to the root joint
    if(joints.size() > 0)
    {
        bool has_position_keys = false;

        for(int c = 0; c < (int)element->controller.size(); c++)
        {
            const an8_controller& ctrl = element->controller[c];

            if(ctrl.name.compare("position") == 0)
            {
                for(int k = 0; k < (int)ctrl.track.pointkey.size(); k++)
                {
                    const an8_pointkey& pkey_in = ctrl.track.pointkey[k];
                    scene::ISkinnedMesh::SPositionKey* pkey = AnimatedMesh->addPositionKey(joints[0].joint);
                    pkey->frame = (irr::f32)pkey_in.frame_index;
                    pkey->position.set((irr::f32)(-pkey_in.value.x), (irr::f32)pkey_in.value.y, (irr::f32)pkey_in.value.z);
                    has_position_keys = true;
                }
            }
            else if(ctrl.name.compare("scale") == 0)
            {
                for(int k = 0; k < (int)ctrl.track.floatkey.size(); k++)
                {
                    const an8_floatkey& fkey_in = ctrl.track.floatkey[k];
                    scene::ISkinnedMesh::SScaleKey* skey = AnimatedMesh->addScaleKey(joints[0].joint);
                    skey->frame = (irr::f32)fkey_in.frame_index;
                    skey->scale.set((irr::f32)fkey_in.value, (irr::f32)fkey_in.value, (irr::f32)fkey_in.value);
                }
            }
        }

        // No position controller: use the element location as a static
        // position key, so the root joint always has a position track.
        if(!has_position_keys)
        {
            scene::ISkinnedMesh::SPositionKey* pkey = AnimatedMesh->addPositionKey(joints[0].joint);
            pkey->frame = 0;
            pkey->position.set((irr::f32)(-element->loc.x), (irr::f32)element->loc.y, (irr::f32)element->loc.z);
        }
    }
}


//----------------------------------------------------------------------------
// Scene loader
//----------------------------------------------------------------------------

scene::IAnimatedMesh* loadAN8Scene(IrrlichtDevice* device, const an8::an8_project& a_file, const std::string& scene_name)
{
    int scene_index = -1;

    for(int i = 0; i < (int)a_file.scenes.size(); i++)
    {
        if(a_file.scenes[i].name.compare(scene_name)==0)
        {
            scene_index = i;
            break;
        }
    }

    if(scene_index < 0)
    {
        std::cout << "No scene found" << std::endl;
        return NULL;
    }

    const an8::an8_scene& mesh_scene = a_file.scenes[scene_index];

    scene::ISceneManager* smgr = device->getSceneManager();

    scene::ISkinnedMesh* mesh = smgr->createSkinnedMesh();

    int framerate = (int)a_file.environment.framerate;
    if(framerate <= 0)
        framerate = 25;

    for(int i = 0; i < (int)mesh_scene.elements.size(); i++)
    {
        const an8::an8_element& element = mesh_scene.elements[i];

        if(element.element_type != ELEMENT_TYPE_FIGURE)
            continue;

        const an8::an8_figure* figure = an8_find_figure(&a_file, element.obj_name);
        if(!figure)
            continue;

        std::vector<an8_joint_record> joints;
        std::vector<an8_nobj_record> nobjs;

        an8_build_bone_tree(&a_file, mesh, NULL, figure->bone, NULL, -1, joints, nobjs);
        an8_apply_weights(&a_file, mesh, figure, joints, nobjs);
        an8_addKeys(&a_file, mesh, scene_index, i, joints);
    }

    mesh->setAnimationSpeed((irr::f32)framerate);
    mesh->finalize();

    return mesh;
}

}
#endif // AN8_IRRLICHT


#endif // AN8_H_INCLUDED
