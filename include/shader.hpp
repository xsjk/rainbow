#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <stdexcept>

class Shader {
    std::unordered_map<std::string, int> locs; // uniform location cache
    int loc(const std::string& n) {
        return locs.count(n) ? locs[n] : (locs[n] = glGetUniformLocation(id, n.c_str()));
    }
public:
    uint32_t id;
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    ~Shader() { glDeleteProgram(id); }
    Shader(const char* vp, const char* fp) { // vertex and fragment shader paths
        auto check = [](uint32_t o, bool p) {
            int ok; 
            char log[512];
            p ? glGetProgramiv(o, GL_LINK_STATUS, &ok) : glGetShaderiv(o, GL_COMPILE_STATUS, &ok);
            if (ok) return;
            p ? glGetProgramInfoLog(o, 512, 0, log) : glGetShaderInfoLog(o, 512, 0, log);
            throw std::runtime_error((p ? "LNK ERR: " : "SH ERR: ") + std::string(log));
        };
        auto load = [&](const char* p, uint32_t t) {
            std::ifstream f(p);
            if (!f.is_open()) throw std::runtime_error("FILE ERR: " + std::string(p));
            std::string src((std::istreambuf_iterator<char>(f.rdbuf())), {});
            const char* c = src.c_str();
            uint32_t sh = glCreateShader(t);
            glShaderSource(sh, 1, &c, nullptr);
            glCompileShader(sh);
            try { check(sh, false); } catch(...) { glDeleteShader(sh); throw; }
            return sh;
        };
        uint32_t v = 0, f = 0;
        try {
            v = load(vp, GL_VERTEX_SHADER);
            f = load(fp, GL_FRAGMENT_SHADER);
            id = glCreateProgram();
            glAttachShader(id, v); 
            glAttachShader(id, f); 
            glLinkProgram(id);
            check(id, true);
            glDeleteShader(v); 
            glDeleteShader(f);
        } catch (...) {
            if (v) glDeleteShader(v);
            if (f) glDeleteShader(f);
            throw;
        }
    }
    void use() { glUseProgram(id); }
    void set(const std::string& n, int v) { glUniform1i(loc(n), v); }
    void set(const std::string& n, float v) { glUniform1f(loc(n), v); }
    void set(const std::string& n, const glm::vec3& v) { glUniform3fv(loc(n), 1, &v[0]); }
    void set(const std::string& n, const glm::mat4& m) { glUniformMatrix4fv(loc(n), 1, 0, &m[0][0]); }
};
