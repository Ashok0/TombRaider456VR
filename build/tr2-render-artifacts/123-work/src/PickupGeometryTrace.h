#pragma once
#include "GL.h"
#include "Log.h"
#include <cstdio>
#include <cwchar>
#include <vector>

namespace tr {
// Called only by the bounded pickup trace, after native validation and all
// shader overrides. Capture the actual VAO inputs, not RenderState::mesh,
// which is not the draw entry point's mesh argument in this engine.
inline void TracePickupGeometry(GLuint program, void* mesh, unsigned first,
                                unsigned count, unsigned frame, int eye) {
    if (eye != 0 || !gl::LoadedSkinApi()) return;
    static unsigned captures=0;
    if (captures>=8) return;
    const unsigned capture=++captures;
    GLint vao=0,ibo=0,previousArray=0,actualProgram=0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING,&vao);
    glGetIntegerv(0x8895 /* GL_ELEMENT_ARRAY_BUFFER_BINDING */,&ibo);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING,&previousArray);
    glGetIntegerv(GL_CURRENT_PROGRAM,&actualProgram);
    const unsigned indexBytes=mesh ? reinterpret_cast<const unsigned*>(mesh)[4] : 4;
    LogF("pickup-geometry: capture=%u frame=%u program=%u actualProgram=%d mesh=%p vao=%d ibo=%d first=%u count=%u indexBytes=%u",
         capture,frame,program,actualProgram,mesh,vao,ibo,first,count,indexBytes);

    wchar_t directory[MAX_PATH]{};
    const DWORD length=GetModuleFileNameW(nullptr,directory,MAX_PATH);
    bool canWrite=length>0 && length<MAX_PATH;
    if(canWrite) {
        wchar_t* slash=wcsrchr(directory,L'\\');
        canWrite=slash!=nullptr;
        if(canWrite) {
            slash[1]=0;
            canWrite=wcscat_s(directory,L"TombRaiderVR-pickup-capture")==0;
            if(canWrite) canWrite=CreateDirectoryW(directory,nullptr) || GetLastError()==ERROR_ALREADY_EXISTS;
        }
    }
    static size_t capturedBytes=0;
    const auto dump=[&](GLenum target,GLuint buffer) {
        if(!buffer || !canWrite) return;
        GLint bytes=0;
        gl::GetBufferParameteriv(target,GL_BUFFER_SIZE,&bytes);
        if(bytes<=0 || bytes>16*1024*1024 || capturedBytes+size_t(bytes)>64*1024*1024) {
            LogF("pickup-geometry: buffer=%u skipped size=%d budget=%zu",buffer,bytes,capturedBytes);
            return;
        }
        wchar_t path[MAX_PATH]{};
        if(swprintf_s(path,L"%s\\%lu-%u-%u.bin",directory,GetCurrentProcessId(),capture,buffer)<0) return;
        FILE* file=nullptr;
        if(_wfopen_s(&file,path,L"wb") || !file) return;
        std::vector<unsigned char> data(size_t(bytes),0);
        gl::GetBufferSubData(target,0,bytes,data.data());
        const size_t written=fwrite(data.data(),1,data.size(),file);
        fclose(file);
        capturedBytes+=data.size();
        LogF("pickup-geometry: buffer=%u bytes=%d written=%zu file=%ls",buffer,bytes,written,path);
    };
    dump(GL_ELEMENT_ARRAY_BUFFER,GLuint(ibo));
    GLuint dumped[8]{};
    unsigned dumpedCount=0;
    for(GLuint slot=0;slot<8;++slot) {
        GLint enabled=0,size=0,type=0,norm=0,stride=0,buffer=0;
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_ENABLED,&enabled);
        if(!enabled) continue;
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_SIZE,&size);
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_TYPE,&type);
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_NORMALIZED,&norm);
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_STRIDE,&stride);
        gl::GetVertexAttribiv(slot,GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING,&buffer);
        void* offset=nullptr;
        gl::GetVertexAttribPointerv(slot,GL_VERTEX_ATTRIB_ARRAY_POINTER,&offset);
        LogF("pickup-geometry: attr=%u size=%d type=0x%X norm=%d stride=%d buffer=%d offset=%zu",
             slot,size,type,norm,stride,buffer,reinterpret_cast<size_t>(offset));
        bool seen=false;
        for(unsigned i=0;i<dumpedCount;++i) if(dumped[i]==GLuint(buffer)) seen=true;
        if(!seen && buffer) {
            dumped[dumpedCount++]=GLuint(buffer);
            gl::BindBuffer(GL_ARRAY_BUFFER,GLuint(buffer));
            dump(GL_ARRAY_BUFFER,GLuint(buffer));
        }
    }
    gl::BindBuffer(GL_ARRAY_BUFFER,GLuint(previousArray));
    for(const char* name:{"aCoord","aTexCoord","aNormal","aLight","aColor"})
        LogF("pickup-geometry: input=%s slot=%d",name,gl::GetAttribLocation(program,name));
    for(unsigned row=0;row<96;++row) {
        char name[32]{};sprintf_s(name,"uJoints[%u]",row);
        const GLint location=gl::GetUniformLocation(program,name);
        if(location<0) continue;
        float value[4]{};gl::GetUniformfv(program,location,value);
        LogF("pickup-geometry: jointRow=%u %.9g %.9g %.9g %.9g",row,value[0],value[1],value[2],value[3]);
    }
}
}
