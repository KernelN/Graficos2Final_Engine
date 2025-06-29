#ifndef RENDERER_H
#define RENDERER_H

#include "../Utils/Export.h"
#include "../Shader/Shader.h"
#include "../Material/Material.h"
#include <mat4x4.hpp>

struct GLFWwindow;

namespace Engine {
	class ENGINE_API Renderer {
	private:
		Shader _shader;
	public:
		Renderer();
		~Renderer();

		bool InitializeGlew();
		void BeginFrame(float r, float g, float b);
		void EndFrame(GLFWwindow* window);
		void GenerateVAO(unsigned int& vao);
		void BindVAO(unsigned int& vao);
		void GenerateLightVAO(unsigned int& lightvao);
		void BindLightVAO(unsigned int& lightvao);
		void BindBufferLight(unsigned int& vbo);
		void GenerateVBO(unsigned int& vbo);
		void BindVBO(unsigned int& vbo, float* vertices, int verticesAmmount);
		void BindLightVBO(unsigned int& lightvbo, float* vertices, int verticesAmmount);
		void BindEBO(unsigned int& ebo, unsigned int* indices, int indicesAmmount);
		void BindMeshEBO(unsigned int& ebo, int indicesAmount, const void* data);
		void UpdateBuffers(unsigned int& vbo, float* vertices, int verticesAmmount);
		void UpdateMeshBuffers(unsigned int& vbo, int verticesAmount, const void* data);
		void UnbindBuffers();
		void DeleteBuffers(unsigned int& vao, unsigned int& vbo, unsigned int& ebo, unsigned int& lightvao);
		void DeleteBuffers(unsigned int& vao, unsigned int& vbo, unsigned int& ebo);
		void CreateAtribPointers(unsigned int shaderAttribIndex, int dataAmmount, int dataSize, int dataPosition);
		void SetShader(Shader& shader);
		void SetMeshAttribPointers(Shader& shader, unsigned int dataAmount, unsigned int vertexSize, unsigned int posOffset, unsigned int normalOffset, unsigned int textureOffset);
		Shader& GetShader();
		//void SetTexAttribPointer(unsigned int shaderID);
		void Draw(Shader& shader, glm::mat4 model, unsigned int& vao, unsigned int& vbo, float* vertices, int verticesAmount, unsigned int* indices, int indicesAmmount, Material* material);
		void DrawLightCube(Shader& shader, glm::mat4 model, unsigned int& vao, unsigned int& vbo, float* vertices, int verticesAmount, unsigned int* indices, int indicesAmmount);
		void DrawSpotLight(Shader& shader, glm::vec3 lightPos, glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float constant, float linear, float quadratic, float cutOff, float outerCutOff);
		void DrawPointLight(Shader& shader, glm::vec3 lightPos, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float constant, float linear, float quadratic, int cantOfLights, int numberOfLight);
		void DrawDirectionalLight(Shader& shader, glm::vec3 lightPos, glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
		void DrawSprite(Shader& shader, unsigned int& vao, unsigned int& vbo, float* vertices, int verticesAmount, unsigned int* indices, int indicesAmmount, glm::mat4 model, Material* material);
		void DrawCamera(Shader& shader, glm::vec3 camPos, glm::mat4 model, glm::mat4 view, glm::mat4 projection);
		void DrawMesh(Shader& shader, unsigned int& vao, unsigned int& vbo, int verticesAmount, const void* dataVertices, int indicesAmmount, unsigned int vertexSize, unsigned int offsetOfVertex, unsigned int offsetOfNormal, unsigned int offsetOfTexture, glm::vec3 color, Material* material, glm::mat4 model);
	};
}
#endif // !RENDERER_H