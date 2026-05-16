FLAGS = -O3 -lglfw3 -lgdi32 -luser32 -luser32 -IC:\VulkanSDK\1.3.290.0\Include -fopenmp
HEADERS = m_engine/m_engine_backend.h

test_release.exe: build_files/main.o build_files/m_engine_backend.o
	gcc -o release_make.exe -O3 build_files/main.o build_files/m_engine_backend.o -lglfw3 -lgdi32 -luser32 -luser32 C:\VulkanSDK\1.3.290.0\Lib\vulkan-1.lib -IC:\VulkanSDK\1.3.290.0\Include -fopenmp --static


build_files/main.o: main.c $(HEADERS)
	gcc -o build_files/main.o -O3 -c main.c $(FLAGS)

build_files/m_engine_backend.o: m_engine/m_engine_backend.c m_engine/m_engine_backend.h
	gcc -o build_files/m_engine_backend.o -O3 -c m_engine/m_engine_backend.c $(FLAGS)
