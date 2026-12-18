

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
		
		if (colorFormat != textureFormat) {
			switch (textureFormat) {
			case VK_FORMAT_R8G8B8A8_SRGB:
				std::cout << commentBeginText << "ktxTexture.vkFormat:   VK_FORMAT_R8G8B8A8_SRGB\n";
				break;
			case VK_FORMAT_R8G8B8A8_UNORM:
				std::cout << commentBeginText << "ktxTexture.vkFormat:   VK_FORMAT_R8G8B8A8_UNORM\n";
				break;
			case VK_FORMAT_R8G8B8_SRGB:
				std::cout << commentBeginText << "ktxTexture.vkFormat:   VK_FORMAT_R8G8B8_SRGB (not supported!)\n";
				break;
			case VK_FORMAT_R8G8B8_UNORM:
				std::cout << commentBeginText << "ktxTexture.vkFormat:   VK_FORMAT_R8G8B8_UNORM (not supported!)\n";
				break;
			default:
				std::cout << commentBeginText << "ktxTexture.vkFormat is " << textureFormat << "\n";
				break;
			}
			switch (colorFormat) {
			case VK_FORMAT_R8G8B8A8_SRGB:
				std::cout << commentBeginText << "Given format:          VK_FORMAT_R8G8B8A8_SRGB\n";
				break;
			case VK_FORMAT_R8G8B8A8_UNORM:
				std::cout << commentBeginText << "Given format:          VK_FORMAT_R8G8B8A8_UNORM\n";
				break;
			case VK_FORMAT_R8G8B8_SRGB:
				std::cout << commentBeginText << "Given format:          VK_FORMAT_R8G8B8_SRGB (not supported!)\n";
				break;
			case VK_FORMAT_R8G8B8_UNORM:
				std::cout << commentBeginText << "Given format:          VK_FORMAT_R8G8B8_UNORM (not supported!)\n";
				break;
			default:
				std::cout << commentBeginText << "Given format is        " << colorFormat << "\n";
				break;
			}
			throw std::runtime_error("Error: Color formats don't match! ");
		}

		std::cout << commentBeginText << "Texture mipmap levels: " << mipLevels << std::endl;
		std::cout << commentBeginText << "Texture layers: " << layerCount << std::endl;
		std::cout << commentBeginText << "Texture height: " << imgHeight << std::endl;
		std::cout << commentBeginText << "Texture width: " << imgWidth << std::endl;

		colorFormat = (VkFormat)textureFormat;

		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(imageSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);
		

		
		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, imageSize, 0, &data);
			memcpy(static_cast<char*>(data), ktxTextureData, imageSize);
		vkUnmapMemory(device, stagingBufferMemory);
		
		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		createImage(imgWidth, imgHeight, mipLevels, VK_SAMPLE_COUNT_1_BIT, colorFormat, VK_IMAGE_TILING_OPTIMAL,
			VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT, 
			VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, imageArray, imageBufferMemory, layerCount, concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
		
		transitionImageLayout(imageArray, colorFormat, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, mipLevels, transferCommandPool, transferQueue, layerCount);
		
		std::cout << commentBeginText << "Format " << transcodeFormat << " selected. " << " (ETC2 = 1, BC5 = 2, BC7 = 3, ASTC = 4)" << std::endl;
		if (transcodeFormat == ETC2 || transcodeFormat == ASTC || transcodeFormat == BC5 || transcodeFormat == BC7) {
			copyBufferToImageMipmapped(stagingBuffer, imageArray, imgWidth, imgHeight, transferCommandPool, transferQueue, mipLevels, true, layerCount);
		}
		else {
			copyBufferToImageMipmapped(stagingBuffer, imageArray, imgWidth, imgHeight, transferCommandPool, transferQueue, mipLevels, false, layerCount);
		}

		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
		ktxTexture_Destroy((ktxTexture*)kTexture);

		transitionImageLayout(imageArray, colorFormat, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, mipLevels, graphicsCommandPool, graphicsQueue, layerCount);
	}

	void copyBufferToImageMipmapped(VkBuffer& buffer, VkImage& image, const uint32_t& width, const uint32_t& height, VkCommandPool commandPool, VkQueue queue, const uint32_t& mipLevels, const bool useBlocks, const uint32_t& layerCount) {
		VkCommandBuffer commandBuffer = beginSingleTimeCommands(commandPool);


		size_t bytesPerPixel = 4; 
		uint32_t nextWidth = 1;
		uint32_t nextHeight = 1;
		uint64_t nextOffset = 0;
		uint64_t levelLayerMemorySize = 0;

		if (width != height) {
			throw std::runtime_error("Texture must be square! ");
		}
		else if (width == 0) {
			throw std::runtime_error("Texture dimensions must be non-zero! ");
		}
		else if (!(width > 0 && !(width & (width-1)))) {
			throw std::runtime_error("Texture size is not power of two!");
		}

		for (uint16_t level = 0; level < mipLevels; ++level) {
			
			if (useBlocks) {
				uint8_t blockSize = 16;
				levelLayerMemorySize = ((nextHeight + 4 - 1) / 4) * ((nextWidth + 4 - 1) / 4) * blockSize * layerCount;
			}
			else {
				levelLayerMemorySize = nextHeight * nextWidth * bytesPerPixel * layerCount;
			}

			VkBufferImageCopy region{};
			region.bufferOffset = nextOffset; 
			region.bufferRowLength = 0; 
			region.bufferImageHeight = 0; 

			region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			region.imageSubresource.mipLevel = mipLevels - level - 1; 
			region.imageSubresource.baseArrayLayer = 0;
			region.imageSubresource.layerCount = layerCount;

			region.imageOffset = { 0, 0, 0 }; 
			region.imageExtent = { 
				nextWidth,
				nextHeight,
				1 
			};

			vkCmdCopyBufferToImage(
				commandBuffer,
				buffer,
				image,
				VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 
				1,
				&region
			);
			nextOffset += levelLayerMemorySize;

			nextWidth = nextWidth * 2;
			nextHeight = nextHeight * 2;
		}
		endSingleTimeCommands(commandBuffer, commandPool, queue);
	}

	void createResourceImageViews(VkImage& imageArray, VkImageView& imageArrayImageView, uint32_t& mipLevels, uint32_t& imageCount, VkFormat colorFormat) {
		imageArrayImageView = createImageView(imageArray, colorFormat, VK_IMAGE_ASPECT_COLOR_BIT, mipLevels, imageCount);
	}
	
	void createResourceImageSampler(uint32_t& mipLevels, VkSampler& imageSampler) {
		VkSamplerCreateInfo samplerInfo{};
		samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;

		samplerInfo.magFilter = VK_FILTER_LINEAR;
		samplerInfo.minFilter = VK_FILTER_LINEAR;

		samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		
		samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK; 

		if (useAnisotropy) {
			samplerInfo.anisotropyEnable = VK_TRUE;
			samplerInfo.maxAnisotropy = selectedAnisotropySamples; 
		}
		else {
			std::cout << "Anisotropy disabled (no device support) \n";
			samplerInfo.anisotropyEnable = VK_FALSE;
			samplerInfo.maxAnisotropy = 1.0f;
		}

		samplerInfo.unnormalizedCoordinates = VK_FALSE;

		samplerInfo.compareEnable = VK_FALSE;
		samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;

		samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR; 
		samplerInfo.minLod = 0.0f; 
		samplerInfo.maxLod = static_cast<float>(mipLevels); 
		samplerInfo.mipLodBias = 0.0f; 

		if (vkCreateSampler(device, &samplerInfo, nullptr, &imageSampler) != VK_SUCCESS) {
			throw std::runtime_error("failed to create texture sampler!");
		}
	}
	
	uint32_t findMaterial(const std::string& materialName, std::vector<Material>& materials) {
		for (auto i = 0; i < materials.size(); ++i) {
			if (materials[i].name == materialName) {
				return i;
			}
		}
		throw std::runtime_error("failed to find material!");
	}

	uint32_t findModel(const std::string& modelName, std::vector<Model>& models) {
		for (auto i = 0; i < models.size(); ++i) {
			if (models[i].name == modelName) {
				return i;
			}
		}
		throw std::runtime_error("failed to find model!");
	}

	bool parseLevel(const std::string& levelPath, std::vector<Model>& models, std::vector<Material>& materials, std::vector<ModelObject>& modelObjects, const std::string& modelFolder) {


		std::ifstream levelFile(levelPath);
		std::vector<ModelObject> transparents;

		if (levelFile.is_open()) {
			std::string block;
			std::string data;

			std::string stringData;
			float x;
			float y;
			float z;

			while (levelFile >> block) {
				if (block == "model" || block == "model{") {
					Model model;

					while (levelFile >> data) {
						if (data == "name") {
							levelFile >> model.name;
						}
						if (data == "path") {
							levelFile >> model.path;
							model.path = modelFolder + model.path;
						}
						if (data == "}") {
							break;
						}
					}
					models.push_back(model);
				}

				if (block == "material" || block == "material{") {
					Material material;

					while (levelFile >> data) {
						if (data == "name") {
							levelFile >> material.name;
						}
						if (data == "color") {
							levelFile >> material.baseColorIndex;
						}
						if (data == "normal") {
							levelFile >> material.normalmapIndex;
						}
						if (data == "specular") {
							levelFile >> material.specular;
						}
						if (data == "roughness") {
							levelFile >> material.roughness;
						}
						if (data == "emission") {
							levelFile >> material.emission;
						}
						if (data == "transparency") {
							levelFile >> material.transparency;
						}
						if (data == "}") {
							break;
						}
					}
					materials.push_back(material);
				}

				if (block == "object" || block == "object{") {
					ModelObject modelObject;

					while (levelFile >> data) {
						if (data == "loc") {
							levelFile >> x >> y >> z;
							modelObject.location = { x, y, z };
						}
						if (data == "rot") {
							levelFile >> x >> y >> z;
							modelObject.rotation = { x, y, z };
						}
						if (data == "sca") {
							levelFile >> x >> y >> z;
							modelObject.scale = { x, y, z };
						}
						if (data == "material") {
							levelFile >> stringData;
							modelObject.materialIndex = findMaterial(stringData, materials);
						}
						if (data == "model") {
							levelFile >> stringData;
							modelObject.modelIndex = findModel(stringData, models);
						}
						if (data == "}") {
							break;
						}
					}
					
					if (materials[modelObject.materialIndex].transparency > 0.999f) {
						modelObjects.push_back(modelObject);
					}
					else {
						transparents.push_back(modelObject);
					}
				}
			}

			for (auto i = 0; i < transparents.size(); ++i) {
				modelObjects.push_back(transparents[i]);
			}

			levelFile.close();
		}
		return true;
	}

	void loadModels() {
		if (!parseLevel(LEVEL_PATH, models, materials, modelObjects, MODEL_FOLDER)) {
			throw std::runtime_error("Failed to read level file!");
		}
		
		for (auto i = 0; i < models.size(); ++i) {
			loadModel(models[i], vertices, indices);
		}
	}

	void loadModel(Model& model, std::vector<Vertex>& modelVertices, std::vector<uint32_t>& modelIndices) {

		model.firstIndex = modelIndices.size();

		tinygltf::Model gltfModel;
		tinygltf::TinyGLTF loader;
		std::string err;
		std::string warn;

		bool ret = loader.LoadASCIIFromFile(&gltfModel, &err, &warn, model.path);

		if (!warn.empty()) {
			std::cout << "\n ------- glTF warning ------ \n" << warn << " --------------------------- \n";
		}

		if (!err.empty()) {
			std::cout << "glTF error: " << err << std::endl;
		}

		if (!ret) {
			throw std::runtime_error("Failed to load glTF model!");
		}
		
		std::unordered_map<Vertex, uint32_t> uniqueVertices{};
		bool hasTangents = false; 

		size_t modelVerticesSize = modelVertices.size();

		for (const auto& mesh : gltfModel.meshes) {
			for (const auto& primitive : mesh.primitives) {
				const tinygltf::Accessor& indexAccessor = gltfModel.accessors[primitive.indices];
				const tinygltf::BufferView& indexBufferView = gltfModel.bufferViews[indexAccessor.bufferView];
				const tinygltf::Buffer& indexBuffer = gltfModel.buffers[indexBufferView.buffer];
				
				const tinygltf::Accessor& posAccessor = gltfModel.accessors[primitive.attributes.at("POSITION")];
				const tinygltf::BufferView& posBufferView = gltfModel.bufferViews[posAccessor.bufferView];
				const tinygltf::Buffer& posBuffer = gltfModel.buffers[posBufferView.buffer];

				const tinygltf::Accessor& normalAccessor = gltfModel.accessors[primitive.attributes.at("NORMAL")];
				const tinygltf::BufferView& normalBufferView = gltfModel.bufferViews[normalAccessor.bufferView];
				const tinygltf::Buffer& normalBuffer = gltfModel.buffers[normalBufferView.buffer];

				hasTangents = primitive.attributes.find("TANGENT") != primitive.attributes.end();
				const tinygltf::Accessor* tangentAccessor = nullptr;
				const tinygltf::BufferView* tangentBufferView = nullptr;
				const tinygltf::Buffer* tangentBuffer = nullptr;

				if (hasTangents) {
					tangentAccessor = &gltfModel.accessors[primitive.attributes.at("TANGENT")];
					tangentBufferView = &gltfModel.bufferViews[tangentAccessor->bufferView];
					tangentBuffer = &gltfModel.buffers[tangentBufferView->buffer];
				}

				bool hasTexCoords = primitive.attributes.find("TEXCOORD_0") != primitive.attributes.end();
				const tinygltf::Accessor* texCoordAccessor = nullptr;
				const tinygltf::BufferView* texCoordBufferView = nullptr;
				const tinygltf::Buffer* texCoordBuffer = nullptr;

				if (hasTexCoords) {
					texCoordAccessor = &gltfModel.accessors[primitive.attributes.at("TEXCOORD_0")];
					texCoordBufferView = &gltfModel.bufferViews[texCoordAccessor->bufferView];
					texCoordBuffer = &gltfModel.buffers[texCoordBufferView->buffer];
				}
				
				for (size_t i = 0; i < posAccessor.count; i++) {
					Vertex vertex{};

					const float* pos = reinterpret_cast<const float*>(&posBuffer.data[posBufferView.byteOffset + posAccessor.byteOffset + i * 12]);
					vertex.pos = { pos[0], pos[1], pos[2] };

					const float* normal = reinterpret_cast<const float*>(&normalBuffer.data[normalBufferView.byteOffset + normalAccessor.byteOffset + i * 12]); 
					vertex.normal = { normal[0], normal[1], normal[2] };

					if (hasTangents) {
						const float* tangent = reinterpret_cast<const float*>(&tangentBuffer->data[tangentBufferView->byteOffset + tangentAccessor->byteOffset + i * 16]); 
						vertex.tangent = { tangent[0], tangent[1], tangent[2] };
						vertex.bitangent = glm::vec3(glm::cross(vertex.normal, vertex.tangent) * tangent[3]); 
					} 

					if (hasTexCoords) {
						const float* texCoord = reinterpret_cast<const float*>(&texCoordBuffer->data[texCoordBufferView->byteOffset + texCoordAccessor->byteOffset + i * 8]);
						vertex.texCoord = { texCoord[0], 1.0f - texCoord[1] }; 
					}
					else {
						vertex.texCoord = { 0.0f, 0.0f };
					}

					vertex.color = { 1.0f, 1.0f, 1.0f };
					
					vertex.materialIndex = 0;

					uniqueVertices[vertex] = static_cast<uint32_t>(modelVertices.size());
					modelVertices.push_back(vertex);
					
				}

				const unsigned char* indexData = &indexBuffer.data[indexBufferView.byteOffset + indexAccessor.byteOffset];

				if (indexAccessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT) {
					const uint16_t* indices16 = reinterpret_cast<const uint16_t*>(indexData);
					for (size_t i = 0; i < indexAccessor.count; i++) {
						modelIndices.push_back(indices16[i] + modelVerticesSize);
					}
				}
				else if (indexAccessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT) {
					const uint32_t* indices32 = reinterpret_cast<const uint32_t*>(indexData);
					for (size_t i = 0; i < indexAccessor.count; i++) {
						modelIndices.push_back(indices32[i] + modelVerticesSize);
					}
				}
				else if (indexAccessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE) {
					const uint8_t* indices8 = reinterpret_cast<const uint8_t*>(indexData);
					for (size_t i = 0; i < indexAccessor.count; i++) {
						modelIndices.push_back(indices8[i] + modelVerticesSize);
					}
				}
				else {
					throw std::runtime_error("glTF component type unsupported!");
				}
			}
		}

		if (!hasTangents) {
			calculateTBN(modelIndices, modelVertices);
		}

		model.indexCount = modelIndices.size() - model.firstIndex;
	}
	
	void calculateTBN(std::vector<uint32_t>& modelIndices, std::vector<Vertex>& modelVertices) {
		uint32_t indicesCount = modelIndices.size();
		uint32_t polygonCount = indicesCount / 3;
		std::cout << commentBeginText << " polygons: " << polygonCount << std::endl;
		
		glm::vec3 initializeValue = { 0.0f, 0.0f, 0.0f };

		glm::vec3 vert0;
		glm::vec3 vert1;
		glm::vec3 vert2;

		glm::vec2 uv0;
		glm::vec2 uv1;
		glm::vec2 uv2;

		glm::vec3 deltaPos1;
		glm::vec3 deltaPos2;

		glm::vec2 deltaUV1;
		glm::vec2 deltaUV2;

		glm::vec3 tangent;
		glm::vec3 bitangent;
		glm::vec3 normal;

		float r;
		
		for (uint32_t polygonIndex = 0; polygonIndex < polygonCount; ++polygonIndex) {
			vert0 = modelVertices[modelIndices[ 3 * polygonIndex ]].pos;
			vert1 = modelVertices[modelIndices[ 3 * polygonIndex + 1 ]].pos;
			vert2 = modelVertices[modelIndices[ 3 * polygonIndex + 2 ]].pos;

			uv0 = modelVertices[modelIndices[ 3 * polygonIndex ]].texCoord;
			uv1 = modelVertices[modelIndices[ 3 * polygonIndex + 1 ]].texCoord;
			uv2 = modelVertices[modelIndices[ 3 * polygonIndex + 2 ]].texCoord;


			if (modelVertices[modelIndices[3 * polygonIndex]].tangent == initializeValue) {
				deltaPos1 = vert1 - vert0;
				deltaPos2 = vert2 - vert0;
				deltaUV1 = uv1 - uv0;
				deltaUV2 = uv2 - uv0;
				
				r = deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y;
				tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) / r;
				normal = modelVertices[modelIndices[3 * polygonIndex]].normal;
				tangent = glm::normalize(tangent - normal * glm::dot(tangent, normal));
				bitangent = glm::cross(normal, tangent);

				modelVertices[modelIndices[3 * polygonIndex]].tangent = tangent;
				modelVertices[modelIndices[3 * polygonIndex]].bitangent = bitangent;
			}

			if (modelVertices[modelIndices[3 * polygonIndex + 1]].tangent == initializeValue) {
				deltaPos1 = vert2 - vert1;
				deltaPos2 = vert0 - vert1;
				deltaUV1 = uv2 - uv1;
				deltaUV2 = uv0 - uv1;

				r = deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y;
				tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) / r;
				normal = modelVertices[modelIndices[3 * polygonIndex + 1]].normal;
				tangent = glm::normalize(tangent - normal * glm::dot(tangent, normal));
				bitangent = glm::cross(normal, tangent);

				modelVertices[modelIndices[3 * polygonIndex + 1]].tangent = tangent;
				modelVertices[modelIndices[3 * polygonIndex + 1]].bitangent = bitangent;
			}

			if (modelVertices[modelIndices[3 * polygonIndex + 2]].tangent == initializeValue) {
				deltaPos1 = vert0 - vert2;
				deltaPos2 = vert1 - vert2;
				deltaUV1 = uv0 - uv2;
				deltaUV2 = uv1 - uv2;

				r = deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y;
				tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) / r;
				normal = modelVertices[modelIndices[3 * polygonIndex + 2]].normal;
				tangent = glm::normalize(tangent - normal * glm::dot(tangent, normal));
				bitangent = glm::cross(normal, tangent);

				modelVertices[modelIndices[3 * polygonIndex + 2]].tangent = tangent;
				modelVertices[modelIndices[3 * polygonIndex + 2]].bitangent = bitangent;
			}

		}
	}

	void generateMipmaps(VkImage image, VkFormat imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels, uint32_t layerCount = 1) {
		VkFormatProperties formatProperties;
		vkGetPhysicalDeviceFormatProperties(physicalDevice, imageFormat, &formatProperties);
		

		if (!(formatProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT)) {
			throw std::runtime_error("texture image format does not support linear blitting!");
		}

		VkImageMemoryBarrier barrier{};


		VkCommandBuffer commandBuffer = beginSingleTimeCommands(graphicsCommandPool);

		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
		barrier.image = image;
		barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		barrier.subresourceRange.baseArrayLayer = 0;
		barrier.subresourceRange.layerCount = layerCount;
		barrier.subresourceRange.levelCount = 1;

		int32_t mipWidth = texWidth;
		int32_t mipHeight = texHeight;

		for (uint32_t i = 1; i < mipLevels; ++i) {

			barrier.subresourceRange.baseMipLevel = i - 1;
			barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
			barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
			barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
			barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

			vkCmdPipelineBarrier(commandBuffer,
				VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0,
				0, nullptr,
				0, nullptr,
				1, &barrier);

			VkImageBlit blit{};
			blit.srcOffsets[0] = { 0, 0, 0 }; 
			blit.srcOffsets[1] = { mipWidth, mipHeight, 1 }; 
			blit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			blit.srcSubresource.mipLevel = i - 1; 
			blit.srcSubresource.baseArrayLayer = 0;
			blit.srcSubresource.layerCount = layerCount;
			blit.dstOffsets[0] = { 0, 0, 0 }; 
			blit.dstOffsets[1] = { mipWidth > 1 ? mipWidth / 2 : 1, mipHeight > 1 ? mipHeight / 2 : 1, 1 };
			blit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			blit.dstSubresource.mipLevel = i; 
			blit.dstSubresource.baseArrayLayer = 0;
			blit.dstSubresource.layerCount = layerCount;

			vkCmdBlitImage(commandBuffer,
				image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1, &blit,
				VK_FILTER_LINEAR);

			barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
			barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
			barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
			barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

			vkCmdPipelineBarrier(commandBuffer,
				VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0,
				0, nullptr,
				0, nullptr,
				1, &barrier);

			if (mipWidth > 1) mipWidth /= 2;
			if (mipHeight > 1) mipHeight /= 2;
		}

		barrier.subresourceRange.baseMipLevel = mipLevels - 1;
		barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
		barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

		vkCmdPipelineBarrier(commandBuffer,
			VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0,
			0, nullptr,
			0, nullptr,
			1, &barrier);

		endSingleTimeCommands(commandBuffer, graphicsCommandPool, graphicsQueue);
	}
	*/

	void createColorResources() {
		VkFormat colorFormat = swapChainImageFormat;

		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		if (queueFamilyIndices.transferFamily != queueFamilyIndices.graphicsFamily) {
			createImage(swapChainExtent.width, swapChainExtent.height, 1, msaaSamples, colorFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, colorImage, colorImageMemory, 1, concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
		}
		else {
			createImage(swapChainExtent.width, swapChainExtent.height, 1, msaaSamples, colorFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, colorImage, colorImageMemory, 1);
		}
		colorImageView = createImageView(colorImage, colorFormat, VK_IMAGE_ASPECT_COLOR_BIT, 1, 1);
	}

	void createVertexBuffer() {
		VkDeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

		
		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);
		

		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
			memcpy(data, vertices.data(), (size_t)bufferSize);
		vkUnmapMemory(device, stagingBufferMemory);

		
		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		if (queueFamilyIndices.transferFamily != queueFamilyIndices.graphicsFamily) {
			createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory, concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
		}
		else {
			createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory);
		}

		copyBuffer(stagingBuffer, vertexBuffer, bufferSize);

		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
	}

	void createIndexBuffer() {
		
		VkDeviceSize bufferSize = sizeof(indices[0]) * indices.size();

		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);
		
		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
			memcpy(data, indices.data(), (size_t)bufferSize);
		vkUnmapMemory(device, stagingBufferMemory);

		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		if (queueFamilyIndices.transferFamily != queueFamilyIndices.graphicsFamily) {
			createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, indexBuffer, indexBufferMemory, concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
		}
		else {
			createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, indexBuffer, indexBufferMemory); 
		}
		
		copyBuffer(stagingBuffer, indexBuffer, bufferSize);

		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
	}

	void createUniformBuffers() {
		VkDeviceSize bufferSize = sizeof(UniformBufferObject);

		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);
		uint32_t concurrentQueueFamilyIndices[2] = { queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.transferFamily.value() };
		unsigned short int concurrentQueueFamilyCount = 2;

		for (auto& modelObject : modelObjects) {
			modelObject.uniformBuffers.resize(MAX_FRAMES_IN_FLIGHT);
			modelObject.uniformBuffersMemory.resize(MAX_FRAMES_IN_FLIGHT);
			modelObject.uniformBuffersMapped.resize(MAX_FRAMES_IN_FLIGHT);

			for (size_t frame = 0; frame < MAX_FRAMES_IN_FLIGHT; ++frame) {
				if (queueFamilyIndices.transferFamily != queueFamilyIndices.graphicsFamily) {
					createBuffer(bufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, modelObject.uniformBuffers[frame], modelObject.uniformBuffersMemory[frame], concurrentQueueFamilyCount, concurrentQueueFamilyIndices);
				}
				else {
					createBuffer(bufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, modelObject.uniformBuffers[frame], modelObject.uniformBuffersMemory[frame]);
				}

				vkMapMemory(device, modelObject.uniformBuffersMemory[frame], 0, bufferSize, 0, &modelObject.uniformBuffersMapped[frame]); 
			}
			
		}
	}

	void createDescriptorPool() {
		std::array<VkDescriptorPoolSize, 3> poolSizes{};
		poolSizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
		poolSizes[0].descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT * modelObjects.size());
		poolSizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		poolSizes[1].descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT * modelObjects.size());
		poolSizes[2].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		poolSizes[2].descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT * modelObjects.size());

		VkDescriptorPoolCreateInfo poolInfo{};
		poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
		poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
		poolInfo.pPoolSizes = poolSizes.data();
		poolInfo.maxSets = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT * modelObjects.size()); 
		
		if (vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS) {
			throw std::runtime_error("failed to create descriptor pool!");
		}
	}

	void createDescriptorSets() {
		for (auto& modelObject : modelObjects) {

			std::vector<VkDescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, descriptorSetLayout);
			modelObject.descriptorSets.resize(MAX_FRAMES_IN_FLIGHT);

			VkDescriptorSetAllocateInfo allocInfo{};
			allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
			allocInfo.descriptorPool = descriptorPool;
			allocInfo.descriptorSetCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);
			allocInfo.pSetLayouts = layouts.data();
			
			if (vkAllocateDescriptorSets(device, &allocInfo, modelObject.descriptorSets.data()) != VK_SUCCESS) {
				throw std::runtime_error("failed to allocate descriptor sets!");
			}


			for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
				VkDescriptorBufferInfo bufferInfo{};
				bufferInfo.buffer = modelObject.uniformBuffers[i];
				bufferInfo.offset = 0;
				bufferInfo.range = sizeof(UniformBufferObject); 

				VkDescriptorImageInfo imageInfo{};
				imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
				imageInfo.imageView = baseColorArrayImageView;
				imageInfo.sampler = baseColorSampler;

				VkDescriptorImageInfo normalInfo{};
				normalInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
				normalInfo.imageView = normalMapArrayImageView;
				normalInfo.sampler = normalMapSampler;

				std::array<VkWriteDescriptorSet, 3> descriptorWrites{};

				descriptorWrites[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
				descriptorWrites[0].dstSet = modelObject.descriptorSets[i];
				descriptorWrites[0].dstBinding = 0; 
				descriptorWrites[0].dstArrayElement = 0; 
				descriptorWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER; 
				descriptorWrites[0].descriptorCount = 1; 
				descriptorWrites[0].pBufferInfo = &bufferInfo; 

				descriptorWrites[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
				descriptorWrites[1].dstSet = modelObject.descriptorSets[i];
				descriptorWrites[1].dstBinding = 1; 
				descriptorWrites[1].dstArrayElement = 0;
				descriptorWrites[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
				descriptorWrites[1].descriptorCount = 1;
				descriptorWrites[1].pImageInfo = &imageInfo;
			
				descriptorWrites[2].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
				descriptorWrites[2].dstSet = modelObject.descriptorSets[i];
				descriptorWrites[2].dstBinding = 2; 
				descriptorWrites[2].dstArrayElement = 0;
				descriptorWrites[2].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
				descriptorWrites[2].descriptorCount = 1;
				descriptorWrites[2].pImageInfo = &normalInfo;



				vkUpdateDescriptorSets(device, static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr); 
			}
		}
	}

	static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
		if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}

		if (key == GLFW_KEY_W || key == GLFW_KEY_UP) {
			if (action == GLFW_PRESS) { arrowUp = true; }
			else if (action == GLFW_RELEASE) { arrowUp = false; }
		}
		if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN) {
			if (action == GLFW_PRESS) { arrowDown = true; }
			else if (action == GLFW_RELEASE) { arrowDown = false; }
		}
		if (key == GLFW_KEY_A || key == GLFW_KEY_LEFT) {
			if (action == GLFW_PRESS) { arrowLeft = true; }
			else if (action == GLFW_RELEASE) { arrowLeft = false; }
		}
		if (key == GLFW_KEY_D || key == GLFW_KEY_RIGHT) {
			if (action == GLFW_PRESS) { arrowRight = true; }
			else if (action == GLFW_RELEASE) { arrowRight = false; }
		}
	}

	static void mouseCallback(GLFWwindow* window, int button, int action, int mods) {
		if (button == GLFW_MOUSE_BUTTON_1 && action == GLFW_PRESS) {
			mousePressed = true;
		}
		if (button == GLFW_MOUSE_BUTTON_1 && action == GLFW_RELEASE) {
			mousePressed = false;
		}
	}

	static void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
		mouseX = xpos;
		mouseY = ypos;
	}

	void setInputListeners() {

		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		
		glfwSetKeyCallback(window, keyCallback);
		glfwSetMouseButtonCallback(window, mouseCallback);
		glfwSetCursorPosCallback(window, cursorPositionCallback);
	}

	void updateSceneChanges(float time) {


		float dt = time - prevFrameTime; 

		float rotationSpeed = 0.4f;
		cameraRotation[2] += rotationSpeed * (mouseX - prevMouseX) / (float)swapChainExtent.width * glm::radians(360.0f);
		if (cameraRotation[2] < 0) { cameraRotation[2] += 2.0f * PI; } 
		else if (cameraRotation[2] > 2.0f * PI) { cameraRotation[2] -= 2.0f * PI; }

		cameraRotation[1] -= rotationSpeed * (mouseY - prevMouseY) / (float)swapChainExtent.width * glm::radians(360.0f);
		if (cameraRotation[1] < -PI/2.0f) { cameraRotation[1] = - PI/2.0f + 0.001; }
		else if (cameraRotation[1] > PI/2.0f) { cameraRotation[1] = PI/2.0f - 0.001; }

		glm::mat4 cameraRotationMatrix = glm::rotate(glm::mat4(1.0f), cameraRotation[2], glm::vec3(0.0f, 0.0f, 1.0f));
		cameraRotationMatrix = glm::rotate(cameraRotationMatrix, cameraRotation[1], glm::vec3(0.0f, 1.0f, 0.0f));
		cameraDirection = cameraRotationMatrix * glm::vec4{ 1.0f, 0.0f, 0.0f, 1.0f };

		float v = cameraMaxSpeed * dt; 
		if (arrowUp) {
			cameraPosVec3 += v * normalize(glm::vec3{ cameraDirection[0], cameraDirection[1], 0.0f }); 
		}
		if (arrowDown) {
			cameraPosVec3 -= v * normalize(glm::vec3{ cameraDirection[0], cameraDirection[1], 0.0f }); 
		}
		if (arrowLeft) {
			cameraPosVec3 -= v * normalize(glm::vec3(glm::cross(glm::vec3(cameraDirection[0], cameraDirection[1], 0.0f), glm::vec3({ 0.0f, 0.0f, 1.0f }))));
		}
		if (arrowRight) {
			cameraPosVec3 += v * normalize(glm::vec3(glm::cross(glm::vec3(cameraDirection[0], cameraDirection[1], 0.0f), glm::vec3({ 0.0f, 0.0f, 1.0f }))));
		}

		prevFrameTime = time;
	}

	void updateUniformBuffer(uint32_t currentImage) {

		static auto startTime = std::chrono::high_resolution_clock::now();
		auto currentTime = std::chrono::high_resolution_clock::now();
		float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

		updateSceneChanges(time);

		for (auto& modelObject : modelObjects) {
			UniformBufferObject ubo{};
		
			ubo.model = modelObject.getModelMatrix();
			ubo.materialIndex = materials[modelObject.materialIndex].baseColorIndex;

			ubo.view = glm::lookAt(glm::vec3(cameraPosVec3), cameraPosVec3 + glm::vec3(cameraDirection[0], cameraDirection[1], cameraDirection[2]), glm::vec3(0.0f, 0.0f, 1.0f));
			ubo.proj = glm::perspective(glm::radians(45.0f), swapChainExtent.width / (float)swapChainExtent.height, 0.01f, 100.0f); 
			ubo.proj[1][1] *= -1; 
			
			ubo.normalMatrix = glm::transpose(glm::inverse(glm::mat3(ubo.model)));
			
			ubo.ambientLight = 0.5f;
			ubo.transparency = materials[modelObject.materialIndex].transparency;
			ubo.specular = materials[modelObject.materialIndex].specular;; 
			
			ubo.lightColor = { 1.0f, 1.0f, 1.0f, 1.0f }; 

			ubo.lightDir = glm::vec4(-1.0f, 1.0f, 1.0f, 1.0f);
			ubo.cameraPos = glm::vec4(cameraPosVec3, 1.0f);

			memcpy(modelObject.uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
		}
	}

	void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
		VkCommandBuffer commandBuffer = beginSingleTimeCommands(transferCommandPool);

			VkBufferCopy copyRegion{};
			copyRegion.srcOffset = 0; 
			copyRegion.dstOffset = 0; 
			copyRegion.size = size;
			
			vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

		endSingleTimeCommands(commandBuffer, transferCommandPool, transferQueue); 
	}

	VkCommandBuffer beginSingleTimeCommands(VkCommandPool commandPool) {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = commandPool;
		allocInfo.commandBufferCount = 1;

		VkCommandBuffer commandBuffer;
		vkAllocateCommandBuffers(device, &allocInfo, &commandBuffer);

		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

		vkBeginCommandBuffer(commandBuffer, &beginInfo);
		return commandBuffer;
	}

	void endSingleTimeCommands(VkCommandBuffer commandBuffer, VkCommandPool commandPool, VkQueue queue) {
		vkEndCommandBuffer(commandBuffer);

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &commandBuffer;

		vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
		vkQueueWaitIdle(queue);
		
		vkFreeCommandBuffers(device, commandPool, 1, &commandBuffer);
	}

	void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height, VkCommandPool commandPool, VkQueue queue, uint32_t layerCount = 1) {
		VkCommandBuffer commandBuffer = beginSingleTimeCommands(commandPool);
			VkBufferImageCopy region{};
			region.bufferOffset = 0; 
			region.bufferRowLength = 0; 
			region.bufferImageHeight = 0; 
			
			region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			region.imageSubresource.mipLevel = 0;
			region.imageSubresource.baseArrayLayer = 0;
			region.imageSubresource.layerCount = layerCount;

			region.imageOffset = { 0, 0, 0 }; 
			region.imageExtent = { 
				width,
				height,
				1 
			};

			vkCmdCopyBufferToImage(
				commandBuffer,
				buffer,
				image,
				VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1,
				&region
			);

		endSingleTimeCommands(commandBuffer, commandPool, queue);
	}

	void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mipLevels, VkCommandPool commandPool, VkQueue queue, uint32_t layerCount = 1) {
		VkCommandBuffer commandBuffer = beginSingleTimeCommands(commandPool);

			VkImageMemoryBarrier barrier{};
			barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
			barrier.oldLayout = oldLayout;
			barrier.newLayout = newLayout;
			barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED; 
			barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED; 

			barrier.image = image;
			barrier.subresourceRange.baseMipLevel = 0;
			barrier.subresourceRange.levelCount = mipLevels;
			barrier.subresourceRange.baseArrayLayer = 0;
			barrier.subresourceRange.layerCount = layerCount;

			if (newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
				barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;

				if (hasStencilComponent(format)) {
					barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
				}
			}
			else {
				barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			}

			VkPipelineStageFlags sourceStage;
			VkPipelineStageFlags destinationStage;

			if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
				barrier.srcAccessMask = 0; 
				barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
				
				sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT; 
				destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT; 
			}
			else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
				barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
				barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

				sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
				destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
			}
			else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
				barrier.srcAccessMask = 0;
				barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

				sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
				destinationStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
			}
			else {
				throw std::invalid_argument("unsupported layout transition!");
			}

			vkCmdPipelineBarrier(
				commandBuffer,
				sourceStage, destinationStage, 
				0,
				0, nullptr,
				0, nullptr,
				1, &barrier
			);

		endSingleTimeCommands(commandBuffer, commandPool, queue);
	}

	uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) {
		VkPhysicalDeviceMemoryProperties memProperties;
		vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
		
		for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
			if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
				return i; 
			}
		}

		throw std::runtime_error("failed to find suitable memory type!");
	}

	void createCommandBuffers() {
		commandBuffers.resize(MAX_FRAMES_IN_FLIGHT);

		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = graphicsCommandPool;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = (uint32_t) commandBuffers.size();

		if (vkAllocateCommandBuffers(device, &allocInfo, commandBuffers.data()) != VK_SUCCESS) {
			throw std::runtime_error("failed to allocate command buffers!");
		}
	}

	void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex) {
		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = 0; 

		if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
			throw std::runtime_error("failed to begin recording command buffer!");
		}

		VkRenderPassBeginInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		renderPassInfo.renderPass = renderPass;
		renderPassInfo.framebuffer = swapChainFramebuffers[imageIndex]; 

		renderPassInfo.renderArea.offset = { 0,0 };
		renderPassInfo.renderArea.extent = swapChainExtent;

		std::array<VkClearValue, 2> clearValues{};
		clearValues[0].color = { {0.50f, 0.60f, 1.0f, 1.0f} };
		clearValues[1].depthStencil = { 1.0f, 0 }; 

		VkClearValue clearColor = { {{0.0f, 0.0f, 0.0f, 1.0f}} }; 
		renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
		renderPassInfo.pClearValues = clearValues.data();

		vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
			
			vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline); 

			VkViewport viewport{};
			viewport.x = 0.0f;
			viewport.y = 0.0f;
			viewport.width = static_cast<float>(swapChainExtent.width);
			viewport.height = static_cast<float>(swapChainExtent.height);
			viewport.minDepth = 0.0f; 
			viewport.maxDepth = 1.0f;
			vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

			VkRect2D scissor{};
			scissor.offset = { 0, 0 };
			scissor.extent = swapChainExtent;
			vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

			VkBuffer vertexBuffers[] = { vertexBuffer };
			VkDeviceSize offsets[] = { 0 };
			vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets); 
			vkCmdBindIndexBuffer(commandBuffer, indexBuffer, 0, VK_INDEX_TYPE_UINT32);
			
			for (const auto& modelObject : modelObjects) {
				vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout, 0, 1, &modelObject.descriptorSets[currentFrame], 0, nullptr);

				
				vkCmdDrawIndexed(commandBuffer, models[modelObject.modelIndex].indexCount, 1, models[modelObject.modelIndex].firstIndex, 0, 0);
			}
		vkCmdEndRenderPass(commandBuffer);

		if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
			throw std::runtime_error("failed to record command buffer!");
		}
	}

	void createSyncObjects() {
		imageAvailableSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
		renderFinishedSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
		inFlightFences.resize(MAX_FRAMES_IN_FLIGHT);

		VkSemaphoreCreateInfo semaphoreInfo{};
		semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

		VkFenceCreateInfo fenceInfo{};
		fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

		for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
			if (vkCreateSemaphore(device, &semaphoreInfo, nullptr, &imageAvailableSemaphores[i]) != VK_SUCCESS
				|| vkCreateSemaphore(device, &semaphoreInfo, nullptr, &renderFinishedSemaphores[i]) != VK_SUCCESS
				|| vkCreateFence(device, &fenceInfo, nullptr, &inFlightFences[i]) != VK_SUCCESS) {
				throw std::runtime_error("failed to create synchronization objects for a frame!");
			}
		}
	}

	void drawFrame() {
		vkWaitForFences(device, 1, &inFlightFences[currentFrame], VK_TRUE, UINT64_MAX); 


		uint32_t imageIndex;
		
		VkResult result = vkAcquireNextImageKHR(device, swapChain, UINT64_MAX, imageAvailableSemaphores[currentFrame], VK_NULL_HANDLE, &imageIndex);
		if (result == VK_ERROR_OUT_OF_DATE_KHR) { 
			recreateSwapChain();
			return;
		}
		else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
			throw std::runtime_error("failed to acquire swap chain image!");
		}

		updateUniformBuffer(currentFrame);

		vkResetFences(device, 1, &inFlightFences[currentFrame]);

		vkResetCommandBuffer(commandBuffers[currentFrame], 0);
		recordCommandBuffer(commandBuffers[currentFrame], imageIndex);


		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

		VkSemaphore waitSemaphores[] = { imageAvailableSemaphores[currentFrame]};
		VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
		submitInfo.waitSemaphoreCount = 1;
		submitInfo.pWaitSemaphores = waitSemaphores;
		submitInfo.pWaitDstStageMask = waitStages;

		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &commandBuffers[currentFrame];

		VkSemaphore signalSemaphores[] = { renderFinishedSemaphores[currentFrame]};
		submitInfo.signalSemaphoreCount = 1;
		submitInfo.pSignalSemaphores = signalSemaphores;

		if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFences[currentFrame]) != VK_SUCCESS) {
			throw std::runtime_error("failed to submit draw command buffer!");
		}

		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = signalSemaphores;

		VkSwapchainKHR swapChains[] = { swapChain };
		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = swapChains;
		presentInfo.pImageIndices = &imageIndex;

		result = vkQueuePresentKHR(presentQueue, &presentInfo);
		
		if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || framebufferResized) {
			framebufferResized = false;
			recreateSwapChain();
		}
		else if (result != VK_SUCCESS) {
			throw std::runtime_error("failed to present swap chain image!");
		}

		currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
	}

	VkSampleCountFlagBits getMaxUsableSampleCount() {
		VkPhysicalDeviceProperties physicalDeviceProperties;
		vkGetPhysicalDeviceProperties(physicalDevice, &physicalDeviceProperties);

		VkSampleCountFlags counts = physicalDeviceProperties.limits.framebufferColorSampleCounts & physicalDeviceProperties.limits.framebufferDepthSampleCounts;
		if (counts & VK_SAMPLE_COUNT_64_BIT) { return VK_SAMPLE_COUNT_64_BIT; };
		if (counts & VK_SAMPLE_COUNT_32_BIT) { return VK_SAMPLE_COUNT_32_BIT; };
		if (counts & VK_SAMPLE_COUNT_16_BIT) { return VK_SAMPLE_COUNT_16_BIT; };
		if (counts & VK_SAMPLE_COUNT_8_BIT) { return VK_SAMPLE_COUNT_8_BIT; };
		if (counts & VK_SAMPLE_COUNT_4_BIT) { return VK_SAMPLE_COUNT_4_BIT; };
		if (counts & VK_SAMPLE_COUNT_2_BIT) { return VK_SAMPLE_COUNT_2_BIT; };

		return VK_SAMPLE_COUNT_1_BIT;
	}

	VkSampleCountFlagBits setSampleCount() {
		if (msaaSamples > maxMsaaSamples) {
			std::cout << commentBeginText << "Selected Multisampling: " << "MSAA x" << maxMsaaSamples << "\t (max. x" << maxMsaaSamples << ")\n";
			return maxMsaaSamples;
		}
		else {
			std::cout << commentBeginText << "Selected Multisampling: " << "MSAA x" << msaaSamples << "\t (max. x" << maxMsaaSamples << ")\n";
			return msaaSamples;
		}
	}

	VkShaderModule createShaderModule(const std::vector<char>& code) {
		VkShaderModuleCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
		createInfo.codeSize = code.size();
		createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

		VkShaderModule shaderModule;
		if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
			throw std::runtime_error("failed to create shader module!");
		}

		return shaderModule;
	}

	VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats) {
		for (const auto& availableFormat : availableFormats) {
			if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
				return availableFormat;
			}
		}
		return availableFormats[0];
	}

	VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) {
		return VK_PRESENT_MODE_FIFO_KHR; 
		
		for (const auto& availablePresentMode : availablePresentModes) {
			if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
				return availablePresentMode;
			}
		}

		return VK_PRESENT_MODE_FIFO_KHR;
	}

	VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities) {
		if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
			return capabilities.currentExtent;
		}
		else {
			int width, height;
			glfwGetFramebufferSize(window, &width, &height);

			VkExtent2D actualExtent = {
				static_cast<uint32_t>(width),
				static_cast<uint32_t>(height)
			};

			actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
			actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

			return actualExtent;
		}
	}

	SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device) {
		SwapChainSupportDetails details;

		vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);


		uint32_t formatCount;
		vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);

		if (formatCount != 0) {
			details.formats.resize(formatCount);
			vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
		}

		uint32_t presentModeCount;
		vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);

		if (presentModeCount != 0) {
			details.presentModes.resize(presentModeCount);
			vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.presentModes.data());
		}

		return details;
	}


	bool formatSupported(VkFormat format) {

		VkFormatProperties props{};
		vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &props);

		return (props.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) != 0;
	}

	void getPhysicalDeviceTextureFormats() {
		VkPhysicalDeviceFeatures deviceFeatures;
		vkGetPhysicalDeviceFeatures(physicalDevice, &deviceFeatures);

		usedTextureFormat = RGBA32;
		usedNormalFormat = RGBA32;
		std::cout << std::endl << commentBeginText << "Supported texture compression formats:" << std::endl;

		if (deviceFeatures.textureCompressionASTC_LDR == VK_TRUE) {
			if (formatSupported(VK_FORMAT_ASTC_4x4_SRGB_BLOCK) && formatSupported(VK_FORMAT_ASTC_4x4_UNORM_BLOCK)) {
				availableTextureFormats.push_back(KTX_TTF_ASTC_4x4_RGBA);
				std::cout << commentBeginText << "\tASTC 4x4" << std::endl;
			}
		}

		if (deviceFeatures.textureCompressionBC == VK_TRUE) {
			if (formatSupported(VK_FORMAT_BC7_SRGB_BLOCK) && formatSupported(VK_FORMAT_BC5_UNORM_BLOCK)) {
				availableTextureFormats.push_back(KTX_TTF_BC7_RGBA);
				availableTextureFormats.push_back(KTX_TTF_BC5_RG);
				usedTextureFormat = BC7;
				usedNormalFormat = BC5; 
				std::cout << commentBeginText << "\tBC5" << std::endl << commentBeginText << "\tBC7" << std::endl;
			}
		}

		if (deviceFeatures.textureCompressionETC2 == VK_TRUE) {
			if (formatSupported(VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK) && formatSupported(VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK)) {
				availableTextureFormats.push_back(KTX_TTF_ETC2_RGBA);
				usedTextureFormat = ETC2;
				std::cout << commentBeginText << "\tETC2" << std::endl;
			}
		}
		
		availableTextureFormats.push_back(KTX_TTF_RGBA32);
		std::cout << commentBeginText << "\tRGBA32" << std::endl << std::endl;
	}

	int rateDeviceSuitability(VkPhysicalDevice device) {

		VkPhysicalDeviceProperties deviceProperties;
		vkGetPhysicalDeviceProperties(device, &deviceProperties);

		VkPhysicalDeviceFeatures deviceFeatures;
		vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

		int score = 0;
		std::cout << std::endl << commentBeginText << deviceProperties.deviceName << ": " << std::endl;
		std::cout << commentBeginText << "\t                          \t\t" << "value \t " << "score" << "\n";

		if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
			std::cout << commentBeginText << "\tVK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:\tTrue\t 50" << "\n"; 
			score += 50;
		} 
		else { 
			std::cout << commentBeginText << "\t                                     \tFalse\t 0" << "\n"; 
		}

		score += (deviceProperties.limits.maxImageDimension2D) * 45 / 65536; 
		score += (deviceProperties.limits.maxImageArrayLayers) * 20 / 2048;
		score += (deviceProperties.limits.maxVertexInputAttributes) * 15 / 64;
		score += (deviceProperties.limits.maxSamplerAnisotropy) * 15 / 16;
		
		if (deviceFeatures.textureCompressionETC2 == VK_TRUE && deviceFeatures.textureCompressionBC == VK_TRUE) {
			score += 1000000;
		}
		if (deviceFeatures.textureCompressionASTC_LDR == VK_TRUE) {
			score += 10000;
		}

		std::cout << commentBeginText << "\tmaxImageDimension2D:      \t\t" << deviceProperties.limits.maxImageDimension2D << " \t " << (deviceProperties.limits.maxImageDimension2D) * 45 / 65536 << "\n";
		std::cout << commentBeginText << "\tmaxImageArrayLayers:      \t\t" << deviceProperties.limits.maxImageArrayLayers << "  \t " << (deviceProperties.limits.maxImageArrayLayers) * 20 / 2048 << "\n";
		std::cout << commentBeginText << "\tmaxVertexInputAttributes: \t\t" << deviceProperties.limits.maxVertexInputAttributes << "   \t " << (deviceProperties.limits.maxVertexInputAttributes) * 15 / 64 << "\n";
		std::cout << commentBeginText << "\tmaxAnisotropySamples:     \t\t" << deviceProperties.limits.maxSamplerAnisotropy << "   \t " << (deviceProperties.limits.maxSamplerAnisotropy) * 15 / 16 << "\n";


		std::cout << commentBeginText << "\tTot: \t\t\t\t\t\t " << score << std::endl; 

		if (!deviceFeatures.geometryShader) {
			return 0;
		}

		QueueFamilyIndices queueFamilyIndices = findQueueFamilies(device);

		bool extensionsSupported = checkDeviceExtensionSupport(device);
		bool swapChainAdequate = false;
		if (extensionsSupported) {
			SwapChainSupportDetails swapChainSupport = querySwapChainSupport(device);
			swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
		}

		maxAnisotropySamples = deviceProperties.limits.maxSamplerAnisotropy;
		selectedAnisotropySamples = maxAnisotropySamples;

		useAnisotropy = true;
		if (!deviceFeatures.samplerAnisotropy) {
			useAnisotropy = false;
		}

		if (!(queueFamilyIndices.isComplete() && extensionsSupported && swapChainAdequate)) {
			return 0;
		}

		return score;
	}

	bool checkDeviceExtensionSupport(VkPhysicalDevice device) {
		uint32_t extensionCount;
		vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

		std::vector<VkExtensionProperties> availableExtensions(extensionCount);
		vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

		std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());

		for (const auto& extension : availableExtensions) {
			requiredExtensions.erase(extension.extensionName);
		}

		return requiredExtensions.empty();
	}

	QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {

		if (selectedQueueFamilyindices.isComplete()) {
			return selectedQueueFamilyindices;
		}

		uint32_t queueFamilyCount = 0;
		vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr); 
		
		std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount); 
		vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data()); 

		int i = 0;
		for (const auto& queueFamily : queueFamilies) {
			if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) { 
				selectedQueueFamilyindices.graphicsFamily = i;
			}

			if ((queueFamily.queueFlags & VK_QUEUE_TRANSFER_BIT) && !(queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)) { 
				selectedQueueFamilyindices.transferFamily = i;
			}

			VkBool32 presentSupport = false;
			vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
			if (presentSupport) {
				selectedQueueFamilyindices.presentFamily = i;
			}

			if (selectedQueueFamilyindices.isComplete()) {
				break;
			}

			i++;
		}
		if (!selectedQueueFamilyindices.isComplete()) {
			selectedQueueFamilyindices.transferFamily = selectedQueueFamilyindices.graphicsFamily;
		}

		return selectedQueueFamilyindices;
	}

	std::vector<const char*> getRequiredExtensions() {
		uint32_t glfwExtensionCount = 0;
		const char** glfwExtensions;
		glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

		std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

		if (enableValidationLayers) {
			extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
		}

		return extensions;
	}

	bool checkValidationLayerSupport() {
		uint32_t layerCount;
		vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

		std::vector<VkLayerProperties> availableLayers(layerCount);
		vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

		for (const char* layerName : validationLayers) {
			bool layerFound = false;

			for (const auto& layerProperties : availableLayers) {
				if (strcmp(layerName, layerProperties.layerName) == 0) {
					layerFound = true;
					break;
				}
			}

			if (!layerFound) {
				return false;
			}
		}

		return true;
	}

	static std::vector<char> readFile(const std::string& filename) {
		std::ifstream file(filename, std::ios::ate | std::ios::binary);

		if (!file.is_open()) {
			throw std::runtime_error("failed to open file! (SPIR-V shader binary)");
		}

		size_t fileSize = (size_t)file.tellg();
		std::vector<char> buffer(fileSize);

		std::cout << commentBeginText << "Succesfully read \"" << filename << "\", file size: " << fileSize << " bytes." << std::endl;

		file.seekg(0);
		file.read(buffer.data(), fileSize);

		file.close();

		return buffer;
	}

	static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
		VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
		VkDebugUtilsMessageTypeFlagsEXT messageType,
		const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
		void* pUserData) {


		std::cerr << " |>_| " << pCallbackData->pMessage << std::endl;

		return VK_FALSE; 

	}
};

int main() {
	HelloTriangleApplication app;

	try {
		app.run();
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl; 
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}