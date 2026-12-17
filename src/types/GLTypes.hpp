#pragma once
#include "ID_Type.hpp"
#include "Types.hpp"

namespace rona {

class ID_Tag_Buffer;
class ID_Tag_Program;
class ID_Tag_Shader;

using BufferID = ID_Type<ui32, ID_Tag_Buffer>;
using ProgramID = ID_Type<ui32, ID_Tag_Program>;
using ShaderID = ID_Type<ui32, ID_Tag_Shader>;

};
