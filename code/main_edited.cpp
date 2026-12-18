

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h> 

#include <iostream>
#include <stdexcept> 
#include <cstdlib> 
#include <vector>
#include <cstring>
#include <map> 
#include <optional> 
#include <set> 

#include <cstdint> 
#include <limits> 
#include <algorithm> 

#include <fstream>

#include <glm/glm.hpp>

#include <array>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include <glm/gtc/matrix_transform.hpp>


#define TINYGLTF_IMPLEMENTATION
#define TINYGLTF_NO_STB_IMAGE
#define TINYGLTF_NO_STB_IMAGE_WRITE
#define TINYGLTF_NO_INCLUDE_STB_IMAGE
#define TINYGLTF_NO_INCLUDE_STB_IMAGE_WRITE
#define TINYGLTF_NO_EXTERNAL_IMAGE
#include <tiny_gltf.h>

#include <chrono>

#include <ktx.h>

#include <unordered_map>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>
#define USE_ALPHA TRUE 
#define FULLSCREEN FALSE 


const float PI = 3.14159265358979323846;
const uint32_t WIDTH = 800; 
const uint32_t HEIGHT = 600; 

const std::string LEVEL_PATH = "levelParse/level.lvl";
const std::string MODEL_FOLDER = "models/";

const int MAX_FRAMES_IN_FLIGHT = 2; 

const char* commentBeginText = " |--| "; 

const std::vector<const char*> validationLayers = {
	"VK_LAYER_KHRONOS_validation"
};

const std::vector<const char*> deviceExtensions = {
	VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

#ifdef NDEBUG
const bool enableValidationLayers = false;
#else
const bool enableValidationLayers = true;
#endif


double prevMouseX = 0;
double prevMouseY = 0;
double mouseX = 0;
double mouseY = 0;

bool mousePressed = false;
bool arrowUp = false;
bool arrowDown = false;
bool arrowLeft = false;
bool arrowRight = false;


VkResult CreateDebugUtilsMessengerEXT(
	VkInstance instance,
	const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
	const VkAllocationCallbacks* pAllocator,
	VkDebugUtilsMessengerEXT* pDebugMessenger) {

	auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
	if (func != nullptr) {
		return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
	}
	else {
		return VK_ERROR_EXTENSION_NOT_PRESENT;
	}
}

void DestroyDebugUtilsMessengerEXT(VkInstance instance,
	VkDebugUtilsMessengerEXT debugMessenger,
	const VkAllocationCallbacks* pAllocator) {

	auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
	if (func != nullptr) {
		func(instance, debugMessenger, pAllocator);
	}
}

struct QueueFamilyIndices {
	std::optional<uint32_t> graphicsFamily;
	std::optional<uint32_t> presentFamily;
	std::optional<uint32_t> transferFamily;

	bool isComplete() {
		return graphicsFamily.has_value() && presentFamily.has_value() && transferFamily.has_value();
	}
};

struct SwapChainSupportDetails {
	VkSurfaceCapabilitiesKHR capabilities{};
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};


struct Vertex {
	glm::vec3 pos = { 0.0f, 0.0f, 0.0f }; 
	glm::vec3 color = { 0.0f, 0.0f, 0.0f }; 
	glm::vec2 texCoord = { 0.0f, 0.0f }; 
	glm::vec3 normal = { 0.0f, 0.0f, 0.0f }; 
	glm::vec3 tangent = { 0.0f, 0.0f, 0.0f }; 
	glm::vec3 bitangent = { 0.0f, 0.0f, 0.0f }; 
	glm::uint32_t materialIndex = 0;
	
	static VkVertexInputBindingDescription getBindingDescription() {
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0; 
		bindingDescription.stride = sizeof(Vertex); 
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX; 

		return bindingDescription;
	}

	static std::array<VkVertexInputAttributeDescription, 7> getAttributeDescriptions() {
		std::array<VkVertexInputAttributeDescription, 7> attributeDescriptions{};
		
		attributeDescriptions[0].binding = 0; 
		attributeDescriptions[0].location = 0; 
		attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(Vertex, pos);

		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT; 
		attributeDescriptions[1].offset = offsetof(Vertex, color);

 		attributeDescriptions[2].binding = 0;
		attributeDescriptions[2].location = 2;
		attributeDescriptions[2].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[2].offset = offsetof(Vertex, texCoord);

		attributeDescriptions[3].binding = 0;
		attributeDescriptions[3].location = 3;
		attributeDescriptions[3].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[3].offset = offsetof(Vertex, normal);

		attributeDescriptions[4].binding = 0;
		attributeDescriptions[4].location = 4;
		attributeDescriptions[4].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[4].offset = offsetof(Vertex, tangent);

		attributeDescriptions[5].binding = 0;
		attributeDescriptions[5].location = 5;
		attributeDescriptions[5].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[5].offset = offsetof(Vertex, bitangent);

		attributeDescriptions[6].binding = 0;
		attributeDescriptions[6].location = 6;
		attributeDescriptions[6].format = VK_FORMAT_R32_UINT;
		attributeDescriptions[6].offset = offsetof(Vertex, materialIndex);


		return attributeDescriptions;
	}

	bool operator==(const Vertex& other) const {
		return pos == other.pos && color == other.color && texCoord == other.texCoord && normal == other.normal && tangent == other.tangent;
	}
};

std::ostream& operator<<(std::ostream& os, Vertex const& m) {
	return os << "{ " << static_cast<float>(m.pos[0]) << ", " << static_cast<float>(m.pos[1]) << ", " << static_cast<float>(m.pos[2]) << " }";
}

namespace std {
	template<> struct hash<Vertex> {
		size_t operator()(Vertex const& vertex) const {				
			return 
				(( (( (
				(hash<glm::vec3>()(vertex.pos) ^
				(hash<glm::vec3>()(vertex.color)		<< 1)) >> 1) ^
				(hash<glm::vec2>()(vertex.texCoord)		<< 1)) >> 1) ^
				(hash<glm::vec3>()(vertex.normal)		<< 1)) >> 1) ^
				(hash<glm::vec3>()(vertex.tangent)		<< 1);
		}
	};
}

struct alignas (16) UniformBufferObject {
	glm::mat4 model{};
	glm::mat4 view{};
	glm::mat4 proj{};
	glm::mat4 normalMatrix{};	

	float ambientLight{};
	float transparency{};
	float specular{};
	uint32_t materialIndex{};

	glm::vec4 lightColor{};

	glm::vec4 lightDir{};
	glm::vec4 cameraPos{};
};

class Material {
public:
	Material()
	{}
	~Material() {}

	std::string name{};
	uint32_t baseColorIndex{};
	uint32_t normalmapIndex{};
	float specular{};
	float roughness{};
	float emission{};
	float transparency{};
};

class Model {
public:
	Model() {}
	~Model() {}

	std::string name{};
	std::string path{};
	uint32_t firstIndex{};
	uint32_t indexCount{};
};

class ModelObject {
public:
	ModelObject() {}
	~ModelObject() {}

	glm::vec3 location{};
	glm::vec3 rotation{};
	glm::vec3 scale{};

	uint32_t modelIndex{};
	uint32_t materialIndex{};

	std::vector<VkBuffer> uniformBuffers;
	std::vector<VkDeviceMemory> uniformBuffersMemory;
	std::vector<void*> uniformBuffersMapped;

	std::vector<VkDescriptorSet> descriptorSets;

	glm::mat4 getModelMatrix() const {
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, location); 
		model = glm::rotate(model, rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
		model = glm::rotate(model, rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::rotate(model, rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::scale(model, scale);

		return model;
	}
};

class ImageObject {
public:
	ImageObject(std::string imagePath = "") :
		path(imagePath),
		index(0),
		stagingBufferOffset(0),
		stagingSize(0),
		mipLevels(0),
		width(0),
		height(0),
		channels(0)
	{
	}
	~ImageObject() {}
	uint16_t index{};
	VkDeviceSize stagingBufferOffset{};
	VkDeviceSize stagingSize{};
	std::string path{};
	uint32_t mipLevels{};
	int width{};
	int height{};
	int channels{};
};

class HelloTriangleApplication {
public:
	void run() {
		initWindow();
		initVulkan();
		mainLoop();
		cleanup(); 
	}
private:

	glm::vec4 cameraLocation = { 0.0f, 0.0f, 0.0f, 1.0f };
	glm::vec4 cameraRotation = { 0.0f, 0.0f, 1.57079632679f, 1.0f };
	glm::vec4 cameraDirection = { 0.0f, 0.0f, 0.0f, 1.0f };
	const float cameraMaxSpeed = 7.0f; 

	GLFWwindow* window{};
	VkInstance instance{};
	VkDebugUtilsMessengerEXT debugMessenger{};
	VkSurfaceKHR surface{};
	VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

	VkDevice device{};

	VkQueue graphicsQueue{};
	VkQueue presentQueue{};
	VkQueue transferQueue{};

	VkSwapchainKHR swapChain{};
	std::vector<VkImage> swapChainImages;
	VkFormat swapChainImageFormat{};
	VkExtent2D swapChainExtent{};

	std::vector<VkImageView> swapChainImageViews;

	VkRenderPass renderPass{};
	VkDescriptorSetLayout descriptorSetLayout{};
	VkPipelineLayout pipelineLayout{};
	VkPipeline graphicsPipeline{};

	std::vector<VkFramebuffer> swapChainFramebuffers;

	VkCommandPool graphicsCommandPool{};
	VkCommandPool transferCommandPool{};


	std::vector<VkCommandBuffer> commandBuffers;

	QueueFamilyIndices selectedQueueFamilyindices{};

	std::vector<VkSemaphore> imageAvailableSemaphores;
	std::vector<VkSemaphore> renderFinishedSemaphores;
	std::vector<VkFence> inFlightFences;

	bool framebufferResized = false;
	uint32_t currentFrame = 0;

	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

	VkBuffer vertexBuffer{};
	VkDeviceMemory vertexBufferMemory{};

	VkBuffer indexBuffer{};
	VkDeviceMemory indexBufferMemory{};

	VkDescriptorPool descriptorPool{};

	std::vector<Material> materials;
	std::vector<Model> models;
	std::vector<ModelObject> modelObjects;
	std::vector<uint32_t> modelsRenderOrder;

	float prevFrameTime = 0.0f;

	uint32_t baseColorMipLevels = 0;
	VkImage baseColorArray{};
	VkImageView baseColorArrayImageView{};
	std::vector<ImageObject> baseColorImages; 
	VkDeviceMemory baseColorBufferMemory{};
	uint32_t baseLayerCount = 0;
	VkSampler baseColorSampler{};

	uint32_t normalMapMipLevels = 0;
	VkImage normalMapArray{};
	VkImageView normalMapArrayImageView{};
	std::vector<ImageObject> normalMapImages; 
	VkDeviceMemory normalMapBufferMemory{};
	uint32_t normalMapLayerCount = 0;
	VkSampler normalMapSampler{};
	
	std::vector <ktx_transcode_fmt_e> availableTextureFormats;
	enum texFormat {
		RGBA32,
		ETC2,
		BC5,
		BC7,
		ASTC
	};
	
	texFormat usedTextureFormat = ETC2;
	texFormat usedNormalFormat = RGBA32;

	float maxAnisotropySamples{};
	float selectedAnisotropySamples{};
	bool useAnisotropy{};
	
	VkImage depthImage{};
	
	VkDeviceMemory depthImageMemory{};

	VkImageView depthImageView{};

	VkSampleCountFlagBits msaaSamples = VK_SAMPLE_COUNT_4_BIT;
	VkSampleCountFlagBits maxMsaaSamples = VK_SAMPLE_COUNT_1_BIT;
	
	VkImage colorImage{};
	VkDeviceMemory colorImageMemory{};
	VkImageView colorImageView{};

	glm::vec3 cameraPosVec3 = glm::vec3(-5.0f, 0.0f, 3.0f);;
		
	void initWindow() {
		glfwInit(); 
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); 

		if (FULLSCREEN) {
			GLFWmonitor* monitor = glfwGetPrimaryMonitor();
			const GLFWvidmode* videoMode = glfwGetVideoMode(monitor);
			int monitorWidth = videoMode->width;
			int monitorHeight = videoMode->height;
			window = glfwCreateWindow(monitorWidth, monitorHeight, "Vulkan Game Engine", monitor, nullptr); 
		}
		else {
			window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr); 
		}
		glfwSetWindowUserPointer(window, this);
		glfwSetFramebufferSizeCallback(window, framebufferResizeCallback); 
	}

	static void framebufferResizeCallback(GLFWwindow* window, int width, int height) {
		auto app = reinterpret_cast<HelloTriangleApplication*>(glfwGetWindowUserPointer(window));
		app->framebufferResized = true;
	}

	void printTime(std::chrono::steady_clock::time_point& start, std::string text) {
		if (false) {
			std::cout << commentBeginText << text << " (" << duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start) << ")" << std::endl;
			start = std::chrono::steady_clock::now();
		}
	}

	void initVulkan() {
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

		createInstance();			printTime(start, "createInstance           ");
		setupDebugMessenger();		printTime(start, "setupDebugMessenger      ");
		createSurface();			printTime(start, "createSurface            ");
		pickPhysicalDevice();		printTime(start, "pickPhysicalDevice       ");
		createLogicalDevice();		printTime(start, "createLogicalDevice      ");
		createSwapChain();			printTime(start, "createSwapChain          ");
		createImageViews();			printTime(start, "createImageViews         ");
		createRenderPass();			printTime(start, "createRenderPass         ");
		createDescriptorSetLayout();printTime(start, "createDescriptorSetLayout");
		createGraphicsPipeline();	printTime(start, "createGraphicsPipeline   ");
		createCommandPools();		printTime(start, "createCommandPools       ");
		createColorResources();		printTime(start, "createColorResources     ");
		createDepthResources();		printTime(start, "createDepthResources     ");
		createFramebuffers();		printTime(start, "createFrameBuffers       ");
		createImageResources();		printTime(start, "createImageResources     ");
		loadModels();				printTime(start, "loadModels               ");
		createVertexBuffer();		printTime(start, "createVertexBuffer       ");
		createIndexBuffer();		printTime(start, "createIndexBuffer        ");
		createUniformBuffers();		printTime(start, "createUniformBuffers     ");
		createDescriptorPool();		printTime(start, "createDescriptorPool     ");
		createDescriptorSets();		printTime(start, "createDescriptorSets     ");
		createCommandBuffers();		printTime(start, "createCommandBuffers     ");
		createSyncObjects();		printTime(start, "createSyncObjects        ");
		setInputListeners();		printTime(start, "setInputListeners        ");
	}

	void mainLoop() {
		while (!glfwWindowShouldClose(window)) { 

			prevMouseX = mouseX;
			prevMouseY = mouseY;

			glfwPollEvents(); 
			drawFrame();
		}

		vkDeviceWaitIdle(device);
	}

	void cleanupSwapChain() {
		vkDestroyImageView(device, colorImageView, nullptr);
		vkDestroyImage(device, colorImage, nullptr);
		vkFreeMemory(device, colorImageMemory, nullptr);

		vkDestroyImageView(device, depthImageView, nullptr);
		vkDestroyImage(device, depthImage, nullptr);
		vkFreeMemory(device, depthImageMemory, nullptr);

		for (size_t i = 0; i < swapChainFramebuffers.size(); i++) {
			vkDestroyFramebuffer(device, swapChainFramebuffers[i], nullptr);
		}

		for (size_t i = 0; i < swapChainImageViews.size(); i++) {
			vkDestroyImageView(device, swapChainImageViews[i], nullptr);
		}

		vkDestroySwapchainKHR(device, swapChain, nullptr); 
	}

	void cleanup() {
		cleanupSwapChain();

		vkDestroySampler(device, baseColorSampler, nullptr);
		vkDestroySampler(device, normalMapSampler, nullptr);

		
		vkDestroyImageView(device, baseColorArrayImageView, nullptr);
		vkDestroyImage(device, baseColorArray, nullptr);
		vkFreeMemory(device, baseColorBufferMemory, nullptr);
		
		vkDestroyImageView(device, normalMapArrayImageView, nullptr);
		vkDestroyImage(device, normalMapArray, nullptr);
		vkFreeMemory(device, normalMapBufferMemory, nullptr);

		for (auto& modelObject : modelObjects) {
			for (size_t i = 0; i < modelObject.uniformBuffersMemory.size(); i++) {
				vkDestroyBuffer(device, modelObject.uniformBuffers[i], nullptr);
				vkFreeMemory(device, modelObject.uniformBuffersMemory[i], nullptr);
			}
		}

		vkDestroyDescriptorPool(device, descriptorPool, nullptr);

		vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);
		vkDestroyBuffer(device, indexBuffer, nullptr);
		vkFreeMemory(device, indexBufferMemory, nullptr);
		vkDestroyBuffer(device, vertexBuffer, nullptr);
		vkFreeMemory(device, vertexBufferMemory, nullptr);
		vkDestroyPipeline(device, graphicsPipeline, nullptr);
		vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
		vkDestroyRenderPass(device, renderPass, nullptr);

		for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
			vkDestroySemaphore(device, renderFinishedSemaphores[i], nullptr);
			vkDestroySemaphore(device, imageAvailableSemaphores[i], nullptr);
			vkDestroyFence(device, inFlightFences[i], nullptr);
		}

		vkDestroyCommandPool(device, graphicsCommandPool, nullptr);
		vkDestroyCommandPool(device, transferCommandPool, nullptr);

		vkDestroyDevice(device, nullptr); 

		if (enableValidationLayers) {
			DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
		}

		vkDestroySurfaceKHR(instance, surface, nullptr);

		vkDestroyInstance(instance, nullptr);
		glfwDestroyWindow(window);
		glfwTerminate();
	}

	void createInstance() {
		if (enableValidationLayers && !checkValidationLayerSupport()) {
			throw std::runtime_error("validationlayers requested, but not available!");
		}

		VkApplicationInfo appInfo{};
		appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
		appInfo.pApplicationName = "Hello Triangle";
		appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.pEngineName = "No engine";
		appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.apiVersion = VK_API_VERSION_1_0;

		VkInstanceCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
		createInfo.pApplicationInfo = &appInfo;

		auto extensions = getRequiredExtensions();
		createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
		createInfo.ppEnabledExtensionNames = extensions.data();

		VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
		if (enableValidationLayers) { 
			createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
			createInfo.ppEnabledLayerNames = validationLayers.data();

			populateDebugMessengerCreateInfo(debugCreateInfo);
			createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
		}
		else {
			createInfo.enabledLayerCount = 0;

			createInfo.pNext = nullptr;
		}

		if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
			throw std::runtime_error("failed to create instance!");
		}


		uint32_t extensionCount = 0; 
		vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr); 

		std::vector<VkExtensionProperties> availableExtensions(extensionCount); 
		vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, availableExtensions.data()); 

		std::cout << commentBeginText << "Available extensions: (" << extensionCount << ")" << std::endl;
		for (const auto& extension : availableExtensions) {
			std::cout << commentBeginText << '\t' << extension.extensionName << std::endl;
		}

		const char** glfwExtensions;
		uint32_t glfwExtensionCount = 0;
		glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

		std::cout << commentBeginText << "Required GLFW extensions (" << glfwExtensionCount << "):" << std::endl;
		for (uint32_t i = 0; i < glfwExtensionCount; ++i) {
			std::cout << commentBeginText << "\t" << glfwExtensions[i] << std::endl;
		}

		checkRequiredExtensionsPresent(availableExtensions, glfwExtensions, glfwExtensionCount);
	}

	void checkRequiredExtensionsPresent(std::vector<VkExtensionProperties> availableExtensions, const char** requiredExtensions, int requiredExtensionCount) {
		bool found;

		for (auto i = 0; i < requiredExtensionCount; ++i) {
			found = false;
			for (const auto& extension : availableExtensions) {
				if (strcmp(requiredExtensions[i], extension.extensionName) == 0) {
					found = true;
				}
			}
			if (!found) {
				throw std::runtime_error("missing required GLFW extension!");
			}
		}
	}

	void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo) {
		createInfo = {};
		createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
		createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
		createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
		createInfo.pfnUserCallback = debugCallback;

	}

	void setupDebugMessenger() {
		if (!enableValidationLayers) return;

		VkDebugUtilsMessengerCreateInfoEXT createInfo;
		populateDebugMessengerCreateInfo(createInfo);

		if (CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS) {
			throw std::runtime_error("failed to set up debug messenger!");
		}
	}

	void createSurface() {
		if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
			throw std::runtime_error("failed to create window surface!");
		}
	}

	void pickPhysicalDevice() {
		uint32_t deviceCount = 0;
		vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

		if (deviceCount == 0) {
			throw std::runtime_error("failed to find GPUs with Vulkan support!");
		}

		std::vector<VkPhysicalDevice> devices(deviceCount);
		vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

		std::multimap <int, VkPhysicalDevice> candidates;

		for (const auto& device : devices) {
			int score = rateDeviceSuitability(device);
			candidates.insert(std::make_pair(score, device));
		}

		if (candidates.rbegin()->first > 0) {
			physicalDevice = candidates.rbegin()->second;
			getPhysicalDeviceTextureFormats();
			maxMsaaSamples = getMaxUsableSampleCount(); 
			msaaSamples = setSampleCount(); 
		}
		else {
			throw std::runtime_error("failed to find a suitable GPU!");
		}
	}

	void createLogicalDevice() {
		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);

		std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
		std::set<uint32_t> uniqueQueueFamilies = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.presentFamily.value(), queueFamilyIndices.transferFamily.value() };

		float queuePriority = 1.0f;
		for (uint32_t queueFamily : uniqueQueueFamilies) {
			VkDeviceQueueCreateInfo queueCreateInfo{};
			queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
			queueCreateInfo.queueFamilyIndex = queueFamily;
			queueCreateInfo.queueCount = 1;
			queueCreateInfo.pQueuePriorities = &queuePriority;
			queueCreateInfos.push_back(queueCreateInfo);
		}

		VkPhysicalDeviceFeatures deviceFeatures{};

		deviceFeatures.samplerAnisotropy = VK_TRUE;
		
		if (usedTextureFormat == ETC2 || usedNormalFormat == ETC2) {
			deviceFeatures.textureCompressionETC2 = VK_TRUE;
		}
		else if (usedTextureFormat == BC7 || usedNormalFormat == BC5) {
			deviceFeatures.textureCompressionBC = VK_TRUE;
		}
		else if (usedTextureFormat == ASTC || usedNormalFormat == ASTC) {
			deviceFeatures.textureCompressionASTC_LDR = VK_TRUE;
		}


		VkDeviceCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

		createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
		createInfo.pQueueCreateInfos = queueCreateInfos.data();

		createInfo.pEnabledFeatures = &deviceFeatures;

		createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
		createInfo.ppEnabledExtensionNames = deviceExtensions.data();

		if (enableValidationLayers) {
			createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
			createInfo.ppEnabledLayerNames = validationLayers.data();
		}
		else {
			createInfo.enabledLayerCount = 0;
		}

		if (vkCreateDevice(physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS) {
			throw std::runtime_error("failed to create logical device!");
		}

		vkGetDeviceQueue(device, queueFamilyIndices.graphicsFamily.value(), 0, &graphicsQueue);
		vkGetDeviceQueue(device, queueFamilyIndices.presentFamily.value(), 0, &presentQueue);
		vkGetDeviceQueue(device, queueFamilyIndices.transferFamily.value(), 0, &transferQueue);
	}

	void recreateSwapChain() {
		int width = 0, height = 0;
		while (width == 0 || height == 0) {
			glfwGetFramebufferSize(window, &width, &height);
			glfwWaitEvents();
		}

		vkDeviceWaitIdle(device); 

		cleanupSwapChain();
		createSwapChain();
		createImageViews(); 
		createColorResources(); 
		createDepthResources(); 
		createFramebuffers(); 
	}

	void createSwapChain() {
		SwapChainSupportDetails swapChainSupport = querySwapChainSupport(physicalDevice);

		VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats);
		VkPresentModeKHR presentMode = chooseSwapPresentMode(swapChainSupport.presentModes);
		VkExtent2D extent = chooseSwapExtent(swapChainSupport.capabilities);

		uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
		if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount) {
			imageCount = swapChainSupport.capabilities.maxImageCount;
		}

		VkSwapchainCreateInfoKHR createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
		createInfo.surface = surface;
		createInfo.minImageCount = imageCount;
		createInfo.imageFormat = surfaceFormat.format;
		createInfo.imageColorSpace = surfaceFormat.colorSpace;
		createInfo.imageExtent = extent;
		createInfo.imageArrayLayers = 1; 
		createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t queueFamilyIndicesList[] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.presentFamily.value() };

		if (queueFamilyIndices.graphicsFamily != queueFamilyIndices.presentFamily) {
			createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
			createInfo.queueFamilyIndexCount = 2;
			createInfo.pQueueFamilyIndices = queueFamilyIndicesList;
		}
		else {
			createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		}

		createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
		createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

		createInfo.presentMode = presentMode;
		createInfo.clipped = VK_TRUE;
		createInfo.oldSwapchain = VK_NULL_HANDLE;

		if (vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapChain) != VK_SUCCESS) {
			throw std::runtime_error("failed to create swap chain!");
		}

		vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr);
		swapChainImages.resize(imageCount);
		vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data());

		swapChainImageFormat = surfaceFormat.format;
		swapChainExtent = extent;

	}

	void createImageViews() {
		swapChainImageViews.resize(swapChainImages.size());

		for (uint32_t i = 0; i < swapChainImages.size(); i++) {
			swapChainImageViews[i] = createImageView(swapChainImages[i], swapChainImageFormat, VK_IMAGE_ASPECT_COLOR_BIT, 1, 1);
		}
	}

	VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, uint32_t mipLevels, uint32_t layerCount) {
		VkImageViewCreateInfo viewInfo{};
		viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		viewInfo.image = image;
		if (layerCount == 1) {
			viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
		}
		else {
			viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
		}
		viewInfo.format = format;
		viewInfo.subresourceRange.aspectMask = aspectFlags; 
		viewInfo.subresourceRange.baseMipLevel = 0;
		viewInfo.subresourceRange.levelCount = mipLevels; 
		viewInfo.subresourceRange.baseArrayLayer = 0;
		viewInfo.subresourceRange.layerCount = layerCount; 

		VkImageView imageView;
		if (vkCreateImageView(device, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
			throw std::runtime_error("failed to create image view!");
		}

		return imageView;
	}

	void createRenderPass() {
		VkAttachmentDescription colorAttachment{};
		colorAttachment.format = swapChainImageFormat; 
		colorAttachment.samples = msaaSamples; 
		colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; 
		colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE; 
		colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE; 
		colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED; 
		colorAttachment.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; 

		VkAttachmentReference colorAttachmentRef{};
		colorAttachmentRef.attachment = 0; 
		colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; 

		VkAttachmentDescription depthAttachment{};
		depthAttachment.format = findDepthFormat(); 
		depthAttachment.samples = msaaSamples; 
		depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
		depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE; 
		depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED; 
		depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

		VkAttachmentReference depthAttachmentRef{};
		depthAttachmentRef.attachment = 1;
		depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

		VkAttachmentDescription colorAttachmentResolve{};
		colorAttachmentResolve.format = swapChainImageFormat;
		colorAttachmentResolve.samples = VK_SAMPLE_COUNT_1_BIT;
		colorAttachmentResolve.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		colorAttachmentResolve.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		colorAttachmentResolve.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		colorAttachmentResolve.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		colorAttachmentResolve.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		colorAttachmentResolve.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR; 

		VkAttachmentReference colorAttachmentResolveRef{};
		colorAttachmentResolveRef.attachment = 2; 
		colorAttachmentResolveRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL; 

		VkSubpassDescription subpass{};
		subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
		subpass.colorAttachmentCount = 1;
		subpass.pColorAttachments = &colorAttachmentRef; 
		subpass.pDepthStencilAttachment = &depthAttachmentRef; 
		subpass.pResolveAttachments = &colorAttachmentResolveRef; 

		VkSubpassDependency dependency{};
		dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
		dependency.dstSubpass = 0;
		dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		dependency.srcAccessMask = 0;
		dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT; 

		std::array<VkAttachmentDescription, 3> attachments = { colorAttachment, depthAttachment, colorAttachmentResolve };

		VkRenderPassCreateInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
		renderPassInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
		renderPassInfo.pAttachments = attachments.data();
		renderPassInfo.subpassCount = 1;
		renderPassInfo.pSubpasses = &subpass;

		renderPassInfo.dependencyCount = 1;
		renderPassInfo.pDependencies = &dependency;

		if (vkCreateRenderPass(device, &renderPassInfo, nullptr, &renderPass) != VK_SUCCESS) {
			throw std::runtime_error("failed to create render pass!");
		}
	}

	void createDescriptorSetLayout() {
		VkDescriptorSetLayoutBinding uboLayoutBinding{};
		uboLayoutBinding.binding = 0;
		uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
		uboLayoutBinding.descriptorCount = 1; 


		uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT; 



		uboLayoutBinding.pImmutableSamplers = nullptr; 
		
		VkDescriptorSetLayoutBinding textureSamplerLayoutBinding{};
		textureSamplerLayoutBinding.binding = 1;
		textureSamplerLayoutBinding.descriptorCount = 1;
		textureSamplerLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		textureSamplerLayoutBinding.pImmutableSamplers = nullptr;
		textureSamplerLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT; 

		VkDescriptorSetLayoutBinding normalMapSamplerLayoutBinding{};
		normalMapSamplerLayoutBinding.binding = 2;
		normalMapSamplerLayoutBinding.descriptorCount = 1;
		normalMapSamplerLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		normalMapSamplerLayoutBinding.pImmutableSamplers = nullptr;
		normalMapSamplerLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT; 
		


		std::array<VkDescriptorSetLayoutBinding, 3> bindings = { uboLayoutBinding, textureSamplerLayoutBinding, normalMapSamplerLayoutBinding };
		VkDescriptorSetLayoutCreateInfo layoutInfo{};
		layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
		layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
		layoutInfo.pBindings = bindings.data();

		if (vkCreateDescriptorSetLayout(device, &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS) {
			throw std::runtime_error("failed to create descriptor set layout!");
		}
	}

	void createGraphicsPipeline() {
		auto vertShaderCode = readFile("shaders/vert.spv");
		auto fragShaderCode = readFile("shaders/frag.spv");

		VkShaderModule vertShaderModule = createShaderModule(vertShaderCode);
		VkShaderModule fragShaderModule = createShaderModule(fragShaderCode);

		VkPipelineShaderStageCreateInfo vertShaderStageInfo{};
		vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
		vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
		vertShaderStageInfo.module = vertShaderModule;
		vertShaderStageInfo.pName = "main";

		VkPipelineShaderStageCreateInfo fragShaderStageInfo{};
		fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
		fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
		fragShaderStageInfo.module = fragShaderModule;
		fragShaderStageInfo.pName = "main"; 

		VkPipelineShaderStageCreateInfo shaderStages[] = { vertShaderStageInfo, fragShaderStageInfo };

		auto bindingDescription = Vertex::getBindingDescription();
		auto attributeDescriptions = Vertex::getAttributeDescriptions();

		VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
		vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
		vertexInputInfo.vertexBindingDescriptionCount = 1;
		vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
		vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
		vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions.data();

		VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
		inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
		inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; 
		inputAssembly.primitiveRestartEnable = VK_FALSE;

		VkPipelineViewportStateCreateInfo viewportState{};
		viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
		viewportState.viewportCount = 1;
		viewportState.scissorCount = 1;

		VkPipelineRasterizationStateCreateInfo rasterizer{};
		rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
		rasterizer.depthClampEnable = VK_FALSE; 
		rasterizer.rasterizerDiscardEnable = VK_FALSE; 
		rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
		rasterizer.lineWidth = 1.0f; 
		rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
		rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;

		rasterizer.depthBiasEnable = VK_FALSE;
		rasterizer.depthBiasConstantFactor = 0.0f; 
		rasterizer.depthBiasClamp = 0.0f; 
		rasterizer.depthBiasSlopeFactor = 0.0f; 

		VkPipelineMultisampleStateCreateInfo multisampling{};
		multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
		multisampling.sampleShadingEnable = VK_FALSE;
		multisampling.rasterizationSamples = msaaSamples; 
		multisampling.minSampleShading = 1.0f; 
		multisampling.pSampleMask = nullptr; 
		multisampling.alphaToCoverageEnable = VK_FALSE; 
		multisampling.alphaToOneEnable = VK_FALSE; 

		
		VkPipelineDepthStencilStateCreateInfo depthStencil{};
		depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
		depthStencil.depthTestEnable = VK_TRUE; 
		depthStencil.depthWriteEnable = VK_TRUE; 
		depthStencil.depthCompareOp = VK_COMPARE_OP_LESS; 
		depthStencil.depthBoundsTestEnable = VK_FALSE; 
		depthStencil.minDepthBounds = 0.0f; 
		depthStencil.maxDepthBounds = 1.0f;
		depthStencil.stencilTestEnable = VK_FALSE; 
		depthStencil.front = {}; 
		depthStencil.back = {};

		VkPipelineColorBlendAttachmentState colorBlendAttachment{};
		colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
		
		if (USE_ALPHA) {
			colorBlendAttachment.blendEnable = VK_TRUE;
			colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
			colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
			colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
			colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
			colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
			colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
		}
		else {
			colorBlendAttachment.blendEnable = VK_FALSE;
			colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE; 
			colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO; 
			colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD; 
			colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE; 
			colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO; 
			colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD; 
		}
				

		VkPipelineColorBlendStateCreateInfo colorBlending{};
		colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
		colorBlending.logicOpEnable = VK_FALSE;
		colorBlending.logicOp = VK_LOGIC_OP_COPY; 
		colorBlending.attachmentCount = 1;
		colorBlending.pAttachments = &colorBlendAttachment;
		colorBlending.blendConstants[0] = 0.0f; 
		colorBlending.blendConstants[1] = 0.0f; 
		colorBlending.blendConstants[2] = 0.0f; 
		colorBlending.blendConstants[3] = 0.0f; 

		std::vector<VkDynamicState> dynamicStates = {
			VK_DYNAMIC_STATE_VIEWPORT,
			VK_DYNAMIC_STATE_SCISSOR
		};
		VkPipelineDynamicStateCreateInfo dynamicState{};
		dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
		dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
		dynamicState.pDynamicStates = dynamicStates.data();

		VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
		pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		pipelineLayoutInfo.setLayoutCount = 1; 
		pipelineLayoutInfo.pSetLayouts = &descriptorSetLayout;
		pipelineLayoutInfo.pushConstantRangeCount = 0; 
		pipelineLayoutInfo.pPushConstantRanges = nullptr; 

		if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
			throw std::runtime_error("failed to create pipeline layout!");
		}

		VkGraphicsPipelineCreateInfo pipelineInfo{};
		pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
		pipelineInfo.stageCount = 2;
		pipelineInfo.pStages = shaderStages;

		pipelineInfo.pVertexInputState = &vertexInputInfo;
		pipelineInfo.pInputAssemblyState = &inputAssembly;
		pipelineInfo.pViewportState = &viewportState;
		pipelineInfo.pRasterizationState = &rasterizer;
		pipelineInfo.pMultisampleState = &multisampling;
		pipelineInfo.pDepthStencilState = nullptr; 
		pipelineInfo.pColorBlendState = &colorBlending;
		pipelineInfo.pDynamicState = &dynamicState;
		pipelineInfo.pDepthStencilState = &depthStencil; 

		pipelineInfo.layout = pipelineLayout;

		pipelineInfo.renderPass = renderPass;
		pipelineInfo.subpass = 0; 

		pipelineInfo.basePipelineHandle = VK_NULL_HANDLE; 
		pipelineInfo.basePipelineIndex = -1; 

		if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline) != VK_SUCCESS) {
			throw std::runtime_error("failed to create graphics pipeline!");
		}

		vkDestroyShaderModule(device, fragShaderModule, nullptr);
		vkDestroyShaderModule(device, vertShaderModule, nullptr);
	}

	void createFramebuffers() {
		swapChainFramebuffers.resize(swapChainImageViews.size()); 

		for (size_t i = 0; i < swapChainImageViews.size(); i++) {
			std::array<VkImageView, 3> attachments = {
				colorImageView, 
				depthImageView, 
				swapChainImageViews[i] 
			};

			VkFramebufferCreateInfo framebufferInfo{};
			framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			framebufferInfo.renderPass = renderPass;
			framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size()); 
			framebufferInfo.pAttachments = attachments.data(); 
			framebufferInfo.width = swapChainExtent.width;
			framebufferInfo.height = swapChainExtent.height;
			framebufferInfo.layers = 1; 

			if (vkCreateFramebuffer(device, &framebufferInfo, nullptr, &swapChainFramebuffers[i]) != VK_SUCCESS) {
				throw std::runtime_error("failed to create framebuffer!");
			}
		}
	}

	void createCommandPools() {
		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);

		VkCommandPoolCreateInfo graphicsPoolInfo{};
		graphicsPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		graphicsPoolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
		graphicsPoolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily.value();

		if (vkCreateCommandPool(device, &graphicsPoolInfo, nullptr, &graphicsCommandPool) != VK_SUCCESS) {
			throw std::runtime_error("failed to create graphics command pool!");
		}

		VkCommandPoolCreateInfo transferPoolInfo{};
		transferPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		transferPoolInfo.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
		transferPoolInfo.queueFamilyIndex = queueFamilyIndices.transferFamily.value();
		
		if (vkCreateCommandPool(device, &transferPoolInfo, nullptr, &transferCommandPool) != VK_SUCCESS) {
			throw std::runtime_error("failed to create transfer command pool!");
		}
		
	}
	
	void createDepthResources() {
		VkFormat depthFormat = findDepthFormat();
		
		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		if (queueFamilyIndices.transferFamily != queueFamilyIndices.graphicsFamily) {
			createImage(swapChainExtent.width, swapChainExtent.height, 1, msaaSamples, depthFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, depthImage, depthImageMemory, 1, concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
		}
		else {
			createImage(swapChainExtent.width, swapChainExtent.height, 1, msaaSamples, depthFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, depthImage, depthImageMemory, 1);
		}
		depthImageView = createImageView(depthImage, depthFormat, VK_IMAGE_ASPECT_DEPTH_BIT, 1, 1);
		
		transitionImageLayout(depthImage, depthFormat, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, 1, graphicsCommandPool, graphicsQueue);
	}

	VkFormat findDepthFormat() {
		return findSupportedFormat(
			{VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT},
			VK_IMAGE_TILING_OPTIMAL,
			VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
		);
	}

	bool hasStencilComponent(VkFormat format) {
		return format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT;
	}

	VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features) {
		for (VkFormat format : candidates) {
			VkFormatProperties props;
			vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &props);

			if (tiling == VK_IMAGE_TILING_LINEAR && (props.linearTilingFeatures & features) == features) {
				return format;
			}
			else if (tiling == VK_IMAGE_TILING_OPTIMAL && (props.optimalTilingFeatures & features) == features) {
				return format;
			}
		}
		throw std::runtime_error("failed to find supported format!");
	}

	void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory, const uint32_t concurrentQueueFamilyCount = 0, const uint32_t concurrentQueueFamilyIndices[] = {} ) {
		VkBufferCreateInfo bufferInfo{};
		bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		bufferInfo.size = size; 
		bufferInfo.usage = usage; 

		if (concurrentQueueFamilyCount != 0) {
			uint32_t lastIndice = concurrentQueueFamilyIndices[0];
			bool useConcurrent = false;
			for (uint32_t i = 1; i < concurrentQueueFamilyCount; ++i) { 
				if (concurrentQueueFamilyIndices[i] != lastIndice) {
					useConcurrent = true;
				}
			}
			if (useConcurrent) {
				bufferInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
				bufferInfo.queueFamilyIndexCount = concurrentQueueFamilyCount;
				bufferInfo.pQueueFamilyIndices = concurrentQueueFamilyIndices;
			}
			else {
				bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			}
		}
		else {
			bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		}

		if (vkCreateBuffer(device, &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
			throw std::runtime_error("failed to create buffer!");
		}

		VkMemoryRequirements memRequirements;
		vkGetBufferMemoryRequirements(device, buffer, &memRequirements);

		VkMemoryAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		allocInfo.allocationSize = memRequirements.size;
		allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties);

		if (vkAllocateMemory(device, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
			throw std::runtime_error("failed to allocate buffer memory!");
		}

		vkBindBufferMemory(device, buffer, bufferMemory, 0); 
	}
	
	void createImage(uint32_t width, uint32_t height, uint32_t mipLevels, VkSampleCountFlagBits numSamples, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory, uint32_t layerCount, const uint32_t concurrentQueueFamilyCount = 0, const uint32_t concurrentQueueFamilyIndices[] = {}) {
		VkImageCreateInfo imageInfo{};
		imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
		imageInfo.imageType = VK_IMAGE_TYPE_2D;
		imageInfo.extent.width = width; 
		imageInfo.extent.height = height; 
		imageInfo.extent.depth = 1;
		imageInfo.mipLevels = mipLevels; 
		imageInfo.arrayLayers = layerCount; 
		imageInfo.format = format; 
		imageInfo.tiling = tiling; 
		imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED; 
		imageInfo.usage = usage; 
		imageInfo.samples = numSamples; 

		if (concurrentQueueFamilyCount != 0) {
			uint32_t lastIndice = concurrentQueueFamilyIndices[0];
			bool useConcurrent = false;
			for (uint32_t i = 1; i < concurrentQueueFamilyCount; ++i) { 
				if (concurrentQueueFamilyIndices[i] != lastIndice) {
					useConcurrent = true;
					break; 
				}
			}
			if (useConcurrent) {
				imageInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
				imageInfo.queueFamilyIndexCount = concurrentQueueFamilyCount;
				imageInfo.pQueueFamilyIndices = concurrentQueueFamilyIndices;
			}
			else {
				imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			}
		}
		else {
			imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		}

		if (vkCreateImage(device, &imageInfo, nullptr, &image) != VK_SUCCESS) {
			throw std::runtime_error("failed to create image!");
		}

		VkMemoryRequirements memRequirements;
		vkGetImageMemoryRequirements(device, image, &memRequirements);

		VkMemoryAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		allocInfo.allocationSize = memRequirements.size;
		allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties);

		if (vkAllocateMemory(device, &allocInfo, nullptr, &imageMemory) != VK_SUCCESS) {
			throw std::runtime_error("failed to allocate image memory!");
		}

		vkBindImageMemory(device, image, imageMemory, 0);
	}

	void createImageResources() {
		std::cout << std::endl << commentBeginText << "Creating basecolors..." << std::endl;
		if (usedTextureFormat == ETC2) {
			createImageResource("ktx-textures/tree_test_basislz.ktx2", baseColorArray, baseColorArrayImageView, baseColorBufferMemory, baseColorMipLevels, baseLayerCount, baseColorSampler, VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK, usedTextureFormat);
		}
		else if (usedTextureFormat == BC7) {
			createImageResource("ktx-textures/tree_test_basislz.ktx2", baseColorArray, baseColorArrayImageView, baseColorBufferMemory, baseColorMipLevels, baseLayerCount, baseColorSampler, VK_FORMAT_BC7_SRGB_BLOCK, usedTextureFormat);
		}
		else {
			createImageResource("ktx-textures/tree_test_b.ktx2", baseColorArray, baseColorArrayImageView, baseColorBufferMemory, baseColorMipLevels, baseLayerCount, baseColorSampler, VK_FORMAT_R8G8B8A8_SRGB, usedTextureFormat);
		}
		
		std::cout << std::endl << commentBeginText << "Creating normals..." << std::endl;
		if (usedNormalFormat == ETC2) {
			createImageResource("ktx-textures/tree_test_norm_basislz.ktx2", normalMapArray, normalMapArrayImageView, normalMapBufferMemory, normalMapMipLevels, normalMapLayerCount, normalMapSampler, VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK, usedNormalFormat);
		}
		else if (usedNormalFormat == BC5) {
			createImageResource("ktx-textures/tree_test_norm_basislz.ktx2", normalMapArray, normalMapArrayImageView, normalMapBufferMemory, normalMapMipLevels, normalMapLayerCount, normalMapSampler, VK_FORMAT_BC5_UNORM_BLOCK, usedNormalFormat);
		}
		else {
			createImageResource("ktx-textures/tree_test_norm_b.ktx2", normalMapArray, normalMapArrayImageView, normalMapBufferMemory, normalMapMipLevels, normalMapLayerCount, normalMapSampler, VK_FORMAT_R8G8B8A8_UNORM, usedNormalFormat);
		}
	}

	void createImageResource(const std::string& imagePath, VkImage& imageArray, VkImageView& imageArrayImageView, VkDeviceMemory& imageBufferMemory, uint32_t& mipLevels, uint32_t& layerCount, VkSampler& imageSampler, VkFormat colorFormat, texFormat transcodeFormat) {
		createResourceImage(imagePath, imageArray, imageArrayImageView, imageBufferMemory, mipLevels, layerCount, colorFormat, transcodeFormat);
		createResourceImageViews(imageArray, imageArrayImageView, mipLevels, layerCount, colorFormat);
		createResourceImageSampler(mipLevels, imageSampler);
	}


	void createResourceImage(const std::string& imagePath, VkImage& imageArray, VkImageView& imageArrayImageView, VkDeviceMemory& imageBufferMemory, uint32_t& mipLevels, uint32_t& layerCount, VkFormat colorFormat, texFormat transcodeFormat) {
		ktxTexture2* kTexture;
		KTX_error_code result = ktxTexture2_CreateFromNamedFile(
			imagePath.c_str(),
			KTX_TEXTURE_CREATE_LOAD_IMAGE_DATA_BIT,
			&kTexture
		);

		if (result != KTX_SUCCESS) {
			std::cout << "KTX error code: " << result << " (ktx_error_code_e), check https:
			throw std::runtime_error("failed to load KTX-texture image!");
		}

		if (ktxTexture2_NeedsTranscoding(kTexture)) {
			if (transcodeFormat == ETC2) {
				if (ktxTexture2_TranscodeBasis(kTexture, KTX_TTF_ETC2_RGBA, 0) != KTX_SUCCESS) {
					throw std::runtime_error("failed to transcode ETC2 formatted KTX-texture!");
				}
			}
			else if (transcodeFormat == BC5) {
				if (ktxTexture2_TranscodeBasis(kTexture, KTX_TTF_BC5_RG, 0) != KTX_SUCCESS) {
					throw std::runtime_error("failed to transcode BC5 formatted KTX-texture!");
				}
			}
			else if (transcodeFormat == BC7) {
				if (ktxTexture2_TranscodeBasis(kTexture, KTX_TTF_BC7_RGBA, 0) != KTX_SUCCESS) {
					throw std::runtime_error("failed to transcode BC7 formatted KTX-texture!");
				}
			}
			else if (transcodeFormat == ASTC) {
				if (ktxTexture2_TranscodeBasis(kTexture, KTX_TTF_ASTC_4x4_RGBA, 0) != KTX_SUCCESS) {
					throw std::runtime_error("failed to transcode ASTC formatted KTX-texture!");
				}
			}
			else if (transcodeFormat == RGBA32) {
				throw std::runtime_error("Warning! RGBA32 should not be transcoded!");
			}
		}
		
		uint32_t imgWidth = kTexture->baseWidth;
		uint32_t imgHeight = kTexture->baseHeight;
		mipLevels = kTexture->numLevels;
		layerCount = kTexture->numLayers;
		uint32_t textureFormat = kTexture->vkFormat;

		ktx_size_t imageSize = ktxTexture_GetDataSize((ktxTexture*)kTexture); 
		std::cout << commentBeginText << "KTX-texture size uncompressed: " << imageSize << " bytes" << std::endl;
		ktx_uint8_t* ktxTextureData = ktxTexture_GetData((ktxTexture*)kTexture);
		



		// and so on...