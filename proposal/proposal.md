# Project Proposal — Constrained Hardware/ECS architecture Game Engine

**Department of Computer Science**
**CPSC 490 Undergraduate Seminar in Computer Science — Proposal for Capstone Project**

**Group 15 — HIBBI-01** · Sponsor: independent
Authors: Padilla, Isaiah (Isaiah714), Qiu, Homan (NomMilk), Ayala, Brian (BrianTheDevGuy), Cole, Brandon (dev-b-cole), Morrell, Isaac (1mphuls3)
Date: 2026-09-22

## 0. Abstract

Game engines play an important role in modern game development by providing the systems responsible for rendering, resource management, memory handling, and the execution of game logic. However, many existing engines are designed to support a broad range of applications and platforms, which can result in significant resource requirements. This can create difficulties for developers specificly working with resource-constrained hardware. At the same time, the way a game engine organizes and processes its data can have a substantial effect on performance, particularly when a game must manage large numbers of entities simultaneously.

The proposed project is a low-level game engine built around older hardware with an Entity Component System (ECS) architecture. The engine will provide direct control over fundamental rendering and game systems while avoiding dependencies on graphics features introduced in later versions of OpenGL. The ECS will organize game data into entities, components, and systems rather than relying primarily on traditional object-oriented game objects. This approach is significant because it introduces data-oriented designand improved memory locality while operating within the limitations of an older graphics API. Implementing these systems together is non-trivial because the engine must balance compatibility, performance, memory management, and modularity without relying on modern graphics functionality.
The primary goals of the project are to develop a functional rendering system, implement an ECS capable of efficiently processing game entities, and create a way for user of the applications to create their own games. The expected outcome is a lightweight engine uses modern architectural techniques to improve performance while maintaining support for legacy hardware. The project will also evaluate the performance and limitations of the ECS architecture approach through testing and example applications.
The remainder of this document describes the background and motivation for the project, the proposed engine architecture and technologies.

## 1. Introduction

The video game industry is the largest and most profitable entertainment industry in the world and at the very heart of it is the game engine. The large video game studios either create their own custom game engines for their own specific needs, or they use commercial game engines. There are also indie developers, of which the vast majority use these commercial game engines. Most indie developers use low-end/constrained hardware. These commercial game engines are designed to handle a wide range of needs but also come with an overhead of features that require high specs. Traditional game engines use the Object-Oriented Programming (OOP) approach which has its strengths and weaknesses. We will be making a game engine that can be run on constrained hardware and will use the Entity-Component-System (ECS). We will make a game using this game engine that will showcase its use but also test and measure the performance with a lot of the same entities. We all have a love of video games and a passion for making video games. This passion has at times required the ability to purchase higher-end hardware that would otherwise not be required for other fields of computer science. Due to this, we know many others are out there, and many might not have the means to acquire the hardware to use these commercial game engines but still want to follow their passion. The game industry historically has always pushed developers to work with the latest and most sophisticated hardware and software tools. This means that modern commercial engines can demand high amounts of computing resources in order to access their substantial capabilities. This is a barrier for students, hobbyists, and independent developers with limited budgets. Lightweight game engines and development tools can help them bypast this barrier.

A game engine is a software framework for developing and executing interactive applications. The game engine manages common tasks. They provide reusable functionality so that way developers don’t have to implement every single low-level operation independently. Common responsibilities of game engines include, but aren’t limited by, rendering, audio, physics, input management, asset management, scripting, scene management, memory management, and platform abstraction. Although these are common responsibilities, not every game engine needs to do all these responsibilities in and can do less or can add to this list. There are game engines that are specifically for 2D games and have no need for 3D rendering or sophisticated physic systems. Game engines only initialize subsystems when are needed due to that costs are introduced when unnecessary capabilities are added.

The importance of game engines is far more than just creating games; it sits between the hardware and the logic and manages resources. The game engine implements custom memory allocation instead of standard OS allocations so that data can be grabbed faster. It provides a unified API so that code doesn’t need to be rewritten for every specific device. It manages assets such as textures, 3D models, audio files and more. It also talks to graphics APIs to translate 3D coordinates into 2D pixels on the screen.

Although performance is important for any application, it is particularly important in game development. Games frequently operate under a real time update cycle. There exists the game loop which is the repeated process that updates the games state and has the resulted frame rendered. A simplified and typical game loop would start with the process input such as reading a keyboard or controller input. Then updating the game states such as entities, movement, or health. Next would be the frame is rendered so it is prepared and displayed in the current game world. This game loop is continuously repeated for every entity in the game while the game is running. If there are thousands of entities, the game engine needs to process all those entities every frame which can be a significant load. This game loop needs to be completed in an amount of time to maintain consistent frame rates or suffer frame drops that are extremely noticeable to players. An example would be that in order to keep 60 frames per second, which is the go to benchmark for gamers and game developers, the time available per frame is 16.67 milliseconds. 

Due to the vast number of features commercial game engines have and tasks they are built to do and the traditional engine architecture of OOD, it introduces bloat of features and hardware requirements that most users don’t need. These requirements include modern high-end CPUs, large amounts of ram capacity and memory bandwidth, dedicated GPUs, and large hard drive space. In object-oriented design, a game object contains properties and behaviors such as position, velocity, health, collision behavior that are grouped inside an object or class. This approach does provide advantages such as encapsulation, inheritance, polymorphism. Along with these advantages, it does bring along challenges as the number and complexity of game objects increase. One challenge would be that code can be harder to maintain when one object directly depends on other objects so if a developer modifies one part of the game, then they are required to make changes elsewhere. Another would be inheritance hierarchies can become increasingly complicated. Lastly would be data locality and the reduction of CPU cache efficiency. Object oriented commonly either stores objects separately or organizes them through pointers. If a system needs to process something across thousands of objects, it needs to jump between different memory locations in order to access those properties.

In order to reduce the time required to access data that is frequently needed, processors use several levels of cache memory. The hierarchy starts with the smallest and fastest level and with each level the amount increases while the speed decreases. In general, the hierarchy is L1 cache, L2 cache, L3 cache, and RAM. The CPU checks to see if the data it’s requesting is in the first hierarchy and if not then it checks the next level and so on. Spatial locality is the tendency for programs to access memory locations near recently accessed locations. There are different ways of organizing entities. There is the Array of Structures (AoS) where each entity contains all of its own data. There is also Structure of Arrays (SoA) where the same type of data is grouped together. If the system only needs to update a single data type like position, in AoS the engine would need to load data types of entities that are needed while SoA can just go to the position array and iterate through the array. This reduces unnecessary memory traffic and improves cache utilization. Constrained hardware may have limited memory bandwidth or smaller caches and would be impacted more by inefficient memory access patterns.

Entity-Component System architecture uses the Data-Oriented Design (DOD) instead of the OOD which is traditionally used in game engines. This architecture pattern for video games structures code DOD. While the traditional OOP approach has every entity in the world as an object, DOD separates data from logic. DOD just uses IDs and pure data structs. Same type components are stored contiguously and the system logic loops through the arrays sequentially. This helps with lowering hardware requirements. In a game world, entities represent individual objects. In ECS, they are represented by an identifier so the game engine can associate different components with it instead of large objects containing all of its own properties as seen in OOP. Components are data associated with entities. In ECS the game engine combines components to represent entities. This allows different types of entities to share components without needing to belong to the same inheritance hierarchy. Systems are what contains the logic that process component combinations in entities separating the logic from the data that it operates on. Examples would be the movement system which is for entities with a position and velocity component or the collision system which is for an entity with collision and position components. ECS architecture can process groups of entities based on their data requirements and can improve composability and reduce dependencies compared to inheritance heavy implementations such as OOP.

As game simulations become more complex, the performance of the architecture used to represent and update the game objects within those simulations becomes an important design choice in developing a game. This is especially relevant as the number of entities simulated increases. A single entity may only perform trivial calculations, like updating position, state, AI, or health, when scaled up into the hundreds or thousands, that becomes tons of data the CPU needs to read from and write to every frame. Different game types have different amounts of workloads placed on them . Puzzle games and platformers would have less of a work load compared to strategy or rougelite games due to the amount of entities that need to be updated repeatedly and tracked. As the number of entities in the game are increased, the workload and performance impact grows. 

These performance considerations are specifically relevant on resource constrained hardware, where limited processing and memory resources can make inefficient data access and computations more apparent. Although modern hardware can compensate for inefficient implementations through pure processing power, not all systems have this level of computational headroom. Understanding how software architecture affects performance under these constraints is important to understand game development and the broader study of data oriented design.

Constrained hardware can be old hardware but doesn’t necessarily have to be. Constrained hardware are computing systems which have limited resources compared to conventional desktop systems. Examples would be the CPU having fewer processing cores or less processing capacity, having less RAM capacity, lack of dedicated GPU so relying on an integrated GPU, limited storage capacity or slower storage devices, and thermal limitations. A handheld gaming device, portable gaming PC’s, or single board computer can be modern and still be constrained hardware. Game developers need to make sure their game runs within their target devices available resources.

The project aims to analyze the performance of an Entity Component System (ECS) architecture when used for an entity dense game running on constrained hardware. Rather than a general purpose game engine, the project will implement a small specialized engine designed to support a single game project, which will act as a controlled environment where a large number of entities could be simulated and the performance can be measured and compared.

The benefits associated with ECS and Data Oriented Design are dependent on the specific workload and implementation of ECS. An architecture that performs well for one type of application or on one type of hardware may provide less benefit under different conditions. The project attempts to measure and evaluate the performance of ECS under an entity heavy game workload, in order to provide insight into when ECS architecture is beneficial and when its advantages may not be significant. Performance measuring measures a metric to test the workloads. Different metrics tests different aspects such as FPS for overall rendering performance, CPU utilization for the CPU workload, Cache misses to see memory access efficiency, as well as many other metrics.

General purpose game engines have the advantage and benefit of flexibility due to trying to support every possible use case, but it also has the drawback of adding complexity to itself. There is also software abstraction where a developer writes software without having to know every hardware detail. General purpose game engines try and support many different rendering backends and have a higher amount of abstraction to increase portability. Specialized engines focus on a smaller set of requirements that are directly needed for its targeted task or use as well as avoid unnecessary amounts of abstraction but at the cost of flexibility and portability.

Our project approach differs from general purpose and commercial game engines because it aims to prioritize controlled performance over functionality breadth. While those commercial engines need to implement all functions necessary to support many types of games, platforms, and even other non-game r, our engine will implement only the systems needed to support our game and workload. This allows us to focus on the ECS architecture itself, in order to maintain and measure performance levels necessary for resource constrained hardware conditions. The final product will consist of a functional game which functions as a demonstration and repeatable workload to benchmark and analyze the performance of ECS architecture.


### 1.1 Related Work

| Existing approach | What it does | Pros | Cons | Why ours differs |
|---|---|---|---|---|
| Unity | General purpose engine with a scene editor, asset pipeline, rendering, physics, scripting, and other tools. | Broad platform support, extensive documentation, and a mature ecosystem. | The large feature set and runtime overhead may include systems a small project does not use. | ECS is the project's foundational architecture, while its implementation remains lightweight and designed for constrained hardware. |
| Unreal Engine | High end general purpose engine with C++ and visual scripting, advanced rendering, asset management, physics, and networking. | Highly feature rich and capable of supporting large, visually complex games across many platforms. | Its complexity and hardware, storage, and memory requirements can exceed the needs of small projects. | Our engine will expose only the systems needed for the game and replace a general purpose design with a smaller ECS first runtime. |
| Godot | Open source general purpose engine using a scene and node model with GDScript, C#, and C++ support. | Lightweight relative to commercial engines, accessible, cross platform, and fully open source. | Its node based architecture differs from sparse set ECS, and some projects may require custom tools or integrations. | We will provide a focused C++ ECS runtime and sparse set implementation for constrained x86 hardware rather than a general purpose node system. |
| Flecs | Lightweight C ECS library based on archetype storage, with entity, component, query, and system features. | Efficiently groups entities with shared component combinations and provides mature ECS functionality. | It does not provide rendering, input, assets, a scene editor, or a complete game runtime. | We will integrate sparse set ECS data management with rendering, input, resource handling, and editor foundations in one engine. |
| EnTT | Lightweight C++ ECS library that organizes component data with sparse sets. | Provides a simple API, flexible component management, and predictable component storage. | It is a library rather than a complete engine and requires additional systems for a playable game. | Our project will use sparse sets while adding the engine infrastructure needed to build and run an entity heavy game. |
| MonoGame | Code first framework providing graphics, audio, input, content, and cross platform runtime support. | Flexible and relatively low level, with no requirement to adopt a large editor or scene model. | Developers must implement or integrate ECS, tooling, scene management, and many higher level systems themselves. | We will provide a more integrated C++ runtime and lightweight editor foundation while keeping the architecture focused and customizable. |
| Bevy | ECS first game engine written in Rust, with modular rendering, scenes, assets, animation, and audio. | Closely matches data oriented ECS principles and offers 2D and 3D features, cross platform support, and modular plugins. | Its Rust programming model and ecosystem can be unfamiliar to developers accustomed to C++. | Our C++ implementation provides sparse set ECS in a language familiar to many game developers and focuses the runtime on constrained hardware. |

General purpose engines such as Unity, Unreal Engine, and Godot support a wide range of game genres and development workflows. Their features cover rendering, physics, scripting, assets, scene editing, audio, networking, and more. This allows developers to move from implementation to a complete application without assembling a separate ecosystem, while detailed documentation, editor and profiling tools, and community resources reduce the effort needed to diagnose problems and find external plugins. These advantages can be valuable for commercial teams with art pipelines, platform requirements, and frequent collaboration [1], [3], [6].

However, a general purpose feature set can also bring resource and architectural costs. A small project may only use a small number of an engines features, but its build may still include large libraries or require a distribution with substantial tooling and runtime dependencies. Developers also have to adopt the engine specific conventions, even if a simpler model would fit their project well or better. Broad support can improve accessibility for developers, but it comes with the tradeoff of architectural flexibility and it does not guarantee memory management and performance optimizations necessary for every use case.

Our engine instead targets older, resource constrained x86 processors and provides the main systems needed to create a game. This narrower scope makes memory bandwidth, CPU cache capacity, processing time, and storage constraints a focus for our engine. Developers can integrate the systems their applications need without repeatedly navigating or disabling a broad collection of built in features. Advanced networking, animation, complex 3D scene management, and large asset pipelines may need to be implemented by the developer or obtained through an external library, but the project prioritizes compatibility and performance over a wide feature set while while implementing enough infrastructure to avoid requiring a developer to design every low level subsystem.

Unity and Unreal Engine also both include ECS systems, Unity has it's DOTS system, while Unreal Engine provides the MassEntity framework. These approaches support parallel processing of many entities and benefit from large professional design and engineering resources. Unity combines ECS concepts with a traditional component based object workflow and an extensive editor, whereas Unreal separates MassEntity systems from the broader UObject and Actor framework used in the core engine by default. However, these systems are built on top of an existing framework, which means the workflow may not be ideal for a project specifically centered around ECS, like an engine with ECS architecture integrated fully into its central systems [2], [4].

Godot provides another open source alternative to the major commercial engines. It uses a scene and node model in which reusable objects form a visual hierarchy and attach scripts or built in components [6]. This model is easy to understand and is effective for scene composition, level organization, and small games. Inheritance, composition, and signal based communication can make individual behaviors clear. For data oriented processing, however, the node hierarchy may require a system to traverse scene owned objects rather than iterate contiguous arrays of one component type. Although Godot is lighter and more accessible than engines such as Unreal, it remains a general purpose tool with a scene system, editor, scripting environment, renderers, and a broad API [5].

Bevy Engine is the closest comparison to our proposed engine because it is also ECS focused. Bevy provides 2D and 3D rendering, scene management, assets, animation, audio, and external plugins for additional workflows. These features show how ECS can form the foundation of a complete engine rather than remain an additional library. Bevy's ecosystem also reduces implementation work, but it is written in Rust and uses an ECS and plugin model that may require developers to learn conventions different from those in C++ game development [8]. C++ makes our implementation more accessible to developers familiar with established game engines and low level graphics APIs, but it also places more responsibility on the project implementation to enforce memory safety and consistent component lifecycles.

MonoGame is more of a middle ground between a game development framework and a complete commercial engine. It provides developers with graphics, input, audio, content loading, and cross platform runtime functionality, while leaving scene structure and application architecture to the developer. This code first system gives developers flexibility and avoids a strict engine wide model, making it useful for developers who want design and architectural control without implementing graphics APIs and resource management. MonoGame does not include a complete ECS or scene editor, so developers must implement those features themselves or use a third party library [7].

Our engine aims to provide a more integrated C++ foundation for a constrained hardware project. ECS behavior, rendering, input, resource loading, update loops, and lightweight scene tooling will use common entity data instead of operating as unrelated subsystems. The project combines the control of a low level framework with a small set of engine abstractions that make ECS directly usable. This provides more structure than MonoGame while remaining more flexible than Unity or Unreal Engine.

ECS libraries such as Flecs and EnTT provide detailed component storage and system processing for developers constructing custom engines. Flecs uses an archetype ECS implementationand provides an in depth API for entities, components, queries, relationships, and system scheduling. EnTT uses a sparse sets implementation and provides a lightweight API for entity and component management. Both libraries offer more implementation work than a first party ECS could provide in this project's timeframe, but ECS alone does not provide rendering, input, assets, a window, a complete update loop, or editor infrastructure. Developers must integrate and maintain these services on their own to create a game [9], [10].

This integration is especially impoprtant when third party systems impose incompatible ownership or lifecycle rules. For example, a renderer may load a mesh before the ECS creates the entity that references it, or a resource manager may retain textures longer than the ECS retains the components that use them. A custom engine can define these relationships once and allow systems to share entity identifiers and component APIs. This approach may be less flexible than combining independent libraries because a change to one storage or rendering policy can affect several modules. Our project reduces that work for the developers by combining sparse set ECS storage with the foundational systems needed to create and run a small 2D game, while retaining boundaries where possible so that storage, rendering, and resource management remain stable.

Flecs uses an Archetypes based ECS model, while EnTT, like our engine, uses a sparse sets implementation. Archetypes group entities that share the same component combinations into tables, where component columns can be iterated in contiguous memory [9], [10]. This layout performs well for systems that process many entities with identical archetypes and makes cross archetype queries straightforward. However, changing an entity's components can move it from one archetype table to another, copy its component values, and update table storage. Frequent insertion or removal can therefore introduce movement or fragmentation overhead, depending on the workload and implementation [11].

A Sparse Set implementation gives each component type a dense component array and a sparse array indexed by entity ID. The dense array contains only active component instances, so a movement system can iterate position and velocity components without examining unrelated entities or empty component entries. The sparse array provides direct entity to dense index lookup, allowing component insertion and removal to update only the affected component type. When a component is removed, the dense array can swap the final component into the removed position to maintain contiguity. This swap may affect component order, but it avoids moving an entire entity and all of its unrelated component data between archetype tables [11].

Sparse sets provide predictable operations for component lookup and iteration. Individual component types remain contiguous in memory, although an entity with multiple components may require the CPU to read several dense arrays. A system can improve cache locality by iterating one component type and retrieving only the other types required for that operation. This layout is less complex to implement than a full archetype system, making it practical for the project timeline while still supporting entity heavy games. Sparse Sets are not inherently faster in every case, Archetypes may benefit workloads dominated by a small number of stable component combinations, while sparse sets may be better for varied combinations or frequent component changes [11].

### 1.2 Problem Statements

| Problem | Addressed by |
|---|---|
| P1 Giving the developers an idea of the core features in the proposed game development framework can be challenging, particularly when showcasing its rendering capabilities, interactive gameplay, and world creation features. A functional demo is needed to validate the framework's usability, demonstrate its performance, and illustrate what developers can achieve in our proposed engine. | Game Demo ([#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)) |
| P2 Developers looking for lightweight adaptable game development frameworks face trade-offs with lower level tools that may require substantial custom implementation and comprehensive game engines that provide more functionality than necessary for a project. This creates a need for a framework that supports efficient game development, cross platform compatibility, flexible rendering, and accessible world creation | Game Engine ([#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)) |

**P1 – Game Demo**

Describing what the features are and the functionality of them in a game engine doesn’t demonstrate that they can work together and how they do so. As systems and features are added and that number increases, complexity is added that cannot always be identified by looking at individual features. Also, doing technical demonstrations may prove that certain features work but doesn’t demonstrate that they can be used to complete a complete game. In addition, showing the features of a game engine does not demonstrate the ECS architecture at work or the performance under realistic conditions.

A game demo solves these problems. A functioning game provides a way to demonstrate how different features and components integrate and interact with each other. It shows that the game engine can be used for its intended purpose and provides enough functionally to support a development workflow. It also shows the ECS in action and provides a more realistic workload since a game requires more than just displaying objects since entities must be able to interact with each other. This requires multiple systems to process and modify entity data. This realistic workload that is shown in the game also provides one for measuring performance.

**P2 – Game Engine**

General purpose game engines can introduce complexity and resource limitations due to being designed to support a wide range of games and development workflow. There are developers that may not need all the features that come along with the complexity and resource limitations. These developers might have hardware limitations such as CPU, RAM, Memory bandwidth and cache, GPU, and storage. The CPU handles the game logic, updates the entities, and processes the inputs its workload increases as the number of entities increases which lower powered CPUs will struggle with. Limited RAM can restrict the complexity and size of games that can be developed. GPU limitations, such as integrated graphics that share system memory with the CPU, can restrict the type of rendering workloads and complexity rendering techniques that those hardware can use. Traditional object oriented design approaches seen in commercial game engines have drawbacks such as inefficient memory access patterns when processing large amounts of entities that impact constrained hardware.

Our game engine hopes to solve those problems. Our specialized game engine hopes to provide the features that are suited for the specific task. It also will use the ECS architecture  and Data Oriented Design to improve data locality and unnecessary memory access to help with constrained hardware.



## 2. Goals and Objectives

- **Goal 1: Game Demo** [Epic: #25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)
  - Objective 1.1: Implement at least 3 enemies for players to interact with [Story: #26](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/26)
  - Objective 1.2: Create a fun gameplay loop by elimating enemies and/or collecting items [Story: #27](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/27)
  - Objective 1.3: Implement player movement and action inputs and level interaction [Story: #28](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/28)
  - Objective 1.4: Design world map and implement building system for players to build walls and other useful buildings [Story: #29](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/29)
- **Goal 2: Game Engine** [Epic: #24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)
  - Objective 2.1: Implement ECS architecture for the engine. [Story: #30](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/30)
  - Objective 2.2: Demonstrate multiplatform compilation for at least Mac, Windows, and Linux. [Story: #31](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/31)
  - Objective 2.3: Create an adaptable real time render system. [Story: #32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)
  - Objective 2.4: Implement visual editor to import models, create objects, and design the game world. [Story: #33](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/33)

## 3. Proposed Approaches

We decided to take the ECS based engine because it ECS adopts a strategy
called Data-Oriented Design (DOD). The alternative we considered is Object
Oriente Programming since it's pretty common in game development. The reason
why we wanted to adopt DOD style engine is this philosophy of design will 
significantly improve the engines performace. Why? Well DOD groups related data
sequentially for the CPU to access the data uninterruptly without committing
cache misses. Cache misses is what causes the performance to drop and OOP
is guilty of that.

We settled on using OpenGL 3.3 as the oldest version. This version of OpenGL 
covers older devices from 2010. This is the oldest we will do since it can 
adopt some of the modern features of OpenGL. We initially thought of using 
OpenGL 2.1, but implementing the rendering pipline would very tedious and 
wouldn't really improve the performance very much. OpenGL 2.1 would have you
call specific functions to do certain operations whereas in OpenGL 3.3 you can
write a custom shader program that can do multiple operations in one spot.

We decided that our engine will tailor to our game demo. We want to program a
game demo using the engine to evaluate the performance and verify benchmarks.
Writing our engine this way will have us naturally avoid unnecessary sub features
and maintain the core goal of making an efficient game engine. We considered
designing a general-based engine like Unity or Unreal, but those engine have a
lot of bloat and does not meet our core goal.

## 4. Required Environment, Resources, and Planned Activities

### Environment & Resources

Framework: OpenGL 3.3

OpenGL is a cross-platform graphics API used to communicate with computers graphics hardware. Rendering systems in a game engine are responsible for taking information about a game world and converting it into an image that is displayed on a screen. This information can be entities position, textures, lighting, geometry, and camera information. OpenGL provides the functionality needed to perform the rendering system process. It also provides an interface for communicating with the GPU and performing operations.

We chose OpenGL 3.3 specifically because it is the oldest version that supports modern features where we can implement the rendering pipeline less tedious by supporting programmable graphics pipeline through shaders. Older graphic APIs have rendering operations handled through predefined functionality. This is not the case with more modern OpenGL versions which use shaders that control how vertices are transformed and how pixels are shaded and developers just write the shaders. It also features instanced rendering which reduces overhead associated with individual draw calls by allowing multiple geometry instances to be drawn using shared geometry data. This is very relevant in entity dense games since it helps optimize them.

There are two main alternatives that we decided not to go with. They are DirectX12 and Vulkan. DirectX12 offers a low-level graphics API and allows control over GPU operations. We decided against it because it is a more demanding implementation and resource management model and because it is primarily associated with Windows. Vulkan offers a modern low level graphics API with GPU resource management. It also introduces far more implementation complexity than we felt was needed for this project, so we decided against that one as well. We felt that OpenGL 3.3 offers a balance between control over the rendering pipeline and implementation complexity. Due to having less complexity, we can dedicate more development time to the ECS architecture. In addition, unlike DirectX 12, it is also cross platform which supports different operating systems. 

Language: C++26 - Have all latest features available and use them when helpful

We chose C++ since it allows us to control how data is stored and allocated, which is important for ECS and Data Oriented Design. C++ allows us to reduce allocation overhead and improve memory locality. Due to it being compiled into native machine code and providing opportunities for optimization at compile time, it will allow us to avoid unnecessary runtime overhead. This will be helpful for constrained hardware with limited CPU and memory budgets. C++ also allows us to implement the Data Oriented Design. We decided on the C++ 26 version it will allow us to take advantage of newer language features where compiler support permits.

Alternative languages were C and C#. C provides very low level control along with minimal runtime overhead but it also requires more manual management. C# has a strong development environment and ecosystem but has the disadvantage of runtime and garbage collection.

Build Tool: CMake - versions 3.3-4.0, is going to be used to build the project

CMake is a cross-platform build-system generation tool that is used to configure software projects and generate build files. It allows us to generate build files for different development environments and build systems. This means we can just define the project structure and build requirements in a file instead of specifying manually how every source file should be compiled and linked. This is useful since game engines contain multiple independent parts and it will become increasingly difficult to manually compile and link each source file.

We chose CMake over alternatives such as Visual Studio project files, Bazel, and Meson. We decided against Visual studio because it’s less convenient for cross-platform development. Bazel seemed overly complex for this project. We decided against Meson because CMake seemed to have a better C++ ecosystem and higher lever configuration system than Meson. 

Libraries...
GLM (OpenGL Mathematics)

GLM is a mathematics library that is designed to work with OpenGL and graphics applications. Computer graphics has many mathematical types and operations commonly used that are essential for a game engine. Nearly every subsystem in a game engine needs to perform mathematical calculations. GLM provides these mathematical types and operations such as vectors, transformations, matrices, quaternions, interpolation, and projection. This gives us the ability to call mathematic operations without having to manually do calculations. This will reduce the possibility of introducing mathematical errors.

There are a few other alternatives. DirectXMath does have a similar functionality, but it’s mostly designed for Microsoft’s graphics ecosystem. Eigen is very powerful but seemed to have far more functionality than our focused project requires. We also had the option of implementing our own custom vectors and matrix classes, but we quickly decided against that since it would increase the time for development and testing. GLM provides the functionality and integration with OpenGL we require in a library.


Glad - provides pointers to the OpenGL framework

We needed a function loader and we decided on GLAD. GLAD generates and provides function declaration and loaded function pointers used to allow access to the OpenGL functions since not all functions are available to all programs. That access depends on the operating system, graphics driver, and OpenGL implementation so without GLAD we would need to deal with platform specific methods to use OpenGL function pointers. GLAD provides access to them while reducing complexity and increasing portability.

There is one other alternative that we considered and that was GLEW (OpenGL Extension Wrangler Library). It provides access to OpenGL functions. We decided to go with GLAD over Glew because it allows us to generate a loader for a specific OpenGL version and extension. 

SDL3 (Simple DirectMedia Layer) - Handle player input, window events, and audio

SDL3 is a cross-platform development library that provides functionality for interacting with operating systems and hardware. Game development has functionality that is necessary for running a game but isn’t directly tied to the game’s internal logic which SDL3 handles. The game engine needs to interact both with the player and parts of the computer it is running on such as window events, input, audio, and more. SDL3 allows us to not have to implement separate operating system specific functionality and keep API consistent.

The alternatives included GLFW and SFML. GLFW is focused on windows and input but less so when it comes to audio. SFML provides graphics, audio, and input but would give us less control over our own renderer.

Assimp (Open Asset Import Library) - To be able to load in assets

Assimp is an asset importing library designed to import 3D models and their associated data from various asset formats. Assets from external software, such as 3D modeling applications, need to be converted into a format the game engine can understand and use which Assimp does for us. Without a way to import 3D models using an asset import library, we would need to implement separate parsers for every model format we want to support since different 3D modeling software files use different formats.

Alternative asset importing libraries are gITF, FBX SDX, or OBJ only loaders. We decided against gIFT, even though it has a strong ecosystem and is modern, because its very specialized and limits the formats our engine can import. FBX SDK does provide support for Autodesk but introduces dependencies on that ecosystem in which licensing is expensive. An OBJ only loader is simple, but it also limits the formats and asset information that would be available to our engine. 

stb_image

We need a way for our game engine to load textures and apply them onto 3D models and stb_image provides that way. It is a lightweight image loading library. It will convert image files that aren’t immediately usable into raw pixel data so that it can be used by OpenGL. It supports common image formats such as PNG, JPEG, GIF, BMP, and TGA. 


Alternatives to stb_image are FreeImage and SDL_image. FeeImage is larger and does provide lots of image format support. SDL_image is an extension library for SDL which we already use. We decided to go with stb_image over the alternatives since is it is relatively small and easy to integrate and it allows us to control when image decoding happens and how that data is stored and uploaded. 

## Implementation

The current prototype demonstrates the central architecture for the proposed game engine. It creates an SDL3 window and OpenGL context, compiles the vertex and fragment shaders, initializes the ECS, creates a camera and a set of cube meshes, and repeatedly processes input, updates the scene, renders the meshes, and draws the editor interface. CMake supplies the build dependencies and links SDL3, Assimp, and Dear ImGui into the engine library, or fetch it when it is not already available so that the prototype remains buildable across the supported environments ([#66](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/66)).

The ECS foundation is established by the entity manager and the generic component manager in `prototype/engine/include/ecs_core`. An entity is represented by a numeric ID, component storage is organized by component type, and component pools store each component by entity ID. The component manager also provides `AddComponent`, `GetComponent`, `HasComponent`, and `GetEntitiesWith` operations, allowing systems to find entities that contain a particular combination of components. This implementation gives the prototype an extensible and data oriented base: gameplay code, rendering code, and editor code can all work with entities and typed components ([#63](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/63)).

The `ModelLoader` in `prototype/engine/include/renderer/model_loader.hpp` and `prototype/engine/src/model_loader.cpp` owns mesh setup and rendering operations. Dear ImGui is initialized together with the SDL3 and OpenGL backends ([#67](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/67)). It currently presents a main menu bar with an FPS counter and editor controls, and SDL events are passed to ImGui before scene input so that mouse interaction in the interface does not unintentionally affect the 3D viewport.

The mesh and transform path is the primary render demonstration in the prototype. The `Mesh` component and the cube vertex and index data in `prototype/engine/include/components/mesh.hpp` ([#82](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/82)). Each mesh stores vertices, triangle indices, a color, and OpenGL buffer and vertex-array IDs. The prototype creates 100 cube entities, each with a `Transform` and `Mesh`, and distributes them into a grid with varied positions and colors. `ModelLoader::SetupMesh` uploads each mesh's positions and normals to vertex buffer objects and its triangles to an element buffer object, while `ModelLoader::DrawMesh` combines the entity transform with the active camera's view and projection matrices and draws the indexed triangles. The prototype currently demonstrates cube rendering from explicitly defined cube geometry, the `LoadModel` entry point is also prepared for Assimp-based model import as that feature is extended.

The editor interaction is implemented through the ImGui menu-bar interface ([#84](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/84)). The Insert menu creates a new cube entity and assigns it a transform and mesh, and the Manipulate menu lets the user select an entity by id number and adjust its position, rotation, and scale values. These edits update the entity's `Transform` component directly, so the next frame is derived from the component values and drawn at the updated location. The prototype also displays the live frame rate, making the build useful not only for visual validation but also for measuring renderer and ECS behavior as the scene grows.

The camera portion of the build combines the `Camera`, `OrbitCamera`, `ActiveCamera`, and `Transform` components ([#92](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/92)). The active camera entity stores field of view and near/far plane values, while the orbit component stores the target, distance, yaw, pitch, and sensitivity settings. The orbit camera system polls mouse button, motion, and wheel events: left-drag rotates the camera, right-drag pans its target, and scrolling changes the distance. On every frame, the system updates the camera's world position and recalculates the view and perspective projection matrices according to the current viewport dimensions. The same active camera data is then passed to `ModelLoader::DrawMesh`, keeping camera behavior and mesh rendering connected through ECS components rather than global renderer state, allowing camera behavior and usage to be flexible as more types are implemented and active camera functionality allows the renderer to switch between multiple cameras and types if necessary.



### Diagrams

![Architecture Diagram](../docs/design/diagrams/architecture.png)

*Figure 1 - High Level architecture of proposed game engine framework. The diagram illustrates two primary project components, the game engine and game demo, as well as the scene editor component. As well as their internal subsystems and relationships between the editor, engine runtime, and game demo*

The architecture is organized around the Game Engine, which provides the shared functionality required by the other components. The Game Demo uses the engine's runtime services to execute gameplay, while the Scene Editor provides tools for creating and configuring content that can be loaded by the runtime.

The engine is divided into several major subsystems, each responsible for a specific area of functionality. These subsystems are designed to work together while maintaining separation between game-specific logic, core engine functionality, and development tools.

![System Context Diagram](../docs/design/Diagrams/system-context-diagram.png)

*Figure 2 - System context of the proposed game engine framework. The diagrame illustrates the primary users as well as their interaction with both the game engine and the game demo*

The system context diagram illustrates how the ECS Game Engine interacts with the external systems, resources, and devices. Due to being the primary system that manages resources and interaction between the game and the hardware, it is at the center of the diagram. The diagram shows what inputs the game engine receives and what it outputs into.

The Low-End OS + Hardware represents the constrained hardware that is the target of this project. The game engine needs to account for the OS and hardware limitations when managing resources and executing game systems.

Assets + Files represent the resources that are obtained externally that the engine loads and uses during operation. These resources are required by the game. Having efficient asset loading is required in order to avoid unnecessary memory consumption.

The ECS Game Demo represents the game that will be developed using this project’s ECS Game Engine. It communicates with the game engine through API calls and events. The game relies on the game engine to manage necessary functionality and provide interfaces to execute its gameplay logic.

Player Input represents the external inputs from the player when playing the game. These inputs can come from supported input devices such as a keyboard and mouse. The game interprets these inputs when received as gameplay actions. Through API’s, these inputs can interact with the game engine in order to execute game logic.

Display + GPU represents the graphics hardware that produces the visuals of the game. 

Audio Device represents the hardware that produces the sound for the game. ECS communicates with the audio device hardware through its subsystems.

![Loop Cycle Diagram](../docs/design/Diagrams/loop_cycle.png)

*Figure 3 - Loop cycle diagram of the engine is going to run its rendering system frame rate and states. The diagram illustrates a step by step sequence of the process that is going to take place when the renderer is running.*

The first node that you see is time synchronization. What this is going to do is the engine will force the computer running the engine to render the frames at a fixed interval of time. Some computers that run this engine can make calculation too fast or too slow. This causes the engine to either run too fast or too slow. So adding fixed time interval will fix that issue so the engine can run consistently on most the computer it runs on. To get into specifics, the engine will grab a resolution clock from the operating system and perform a time interval calcuation to use as a small cooldown before updating the next frame.

Input processing grabs the input from the user and uses that signal to update certain parts of the engine. For example, if the player clicks some buttons on the interface, looks around using the camera, or exits the application. The engine will grab the user input state from the operating system and send that signal to their respective parts of the engine. The signal is passed through one time, the engine doesn't read when an input was released, it only reads when an input is pressed.

Fixed Simulation works similarly to time synchronization. This node make sure the objects that are being updated in the engine world are stable and consistent with various hardware. Basically, this part of the loop cycle will grab the time interval from the time synchronization calculation and multiply that value with the calculation being used to update various objects in the engine.

Collision update is a simple node that bascially checks if there is objects touching or overlapping eachother. The engine will recognize this if the object is touching a bounding box. This bounding box will stop object from going through another object. If there is no bounding box, the object will keep moving.

Frame rendering is where the engine will render all the objects. This is the final step where it basically puts all the previous steps together and runs all at the same time.



### Specs and Design Documents

| Document | Kind | Covers | Issues |
|---|---|---|---|
| docs/design/system-context-diagram.md | design | system context diagram | #47 |
| docs/design/architecture.md | design | architechture diagrams | #48 |
| docs/specs/game-engine.md | specification | game engine requirements | #49 |
| docs/specs/game-demo.md | specification | game demo requirements | #49 |

**System Context Design**

**System Context**

The ECS Game Engine handles entity-component-system management, rendering, audio, input processing, and asset management.

The ECS Game Demo uses the engine's APIs to implement gameplay and demonstrate engine functionality.

**Components**

The rendering system is responsible for processing rendering requests and submitting graphics commands. The rendering API allows the rendering system to communicate with the GPU. It is located in the engine source.

The audio system handles sound playback and audio resource management. The audio API allows the audio system to communicate with the audio device. It is located in the engine source.

The input System receives and processes player input events through input polling and event callbacks. It is located in the engine source.

The asset manager loads and manages textures, models, shaders, and other resources. It is located in the engine source.

The OS/Platform layer provides access to operating system services and hardware interfaces. It is located in the engine source.
\
\
\
\
**Architecture Design**

The proposed project consists of two primary components: the Game Engine and the Game Demo, as well as an Editor application for the engine. These systems form a lightweight game engine framework to provide developers with the core foundation to develop games.

The Game Engine serves as the foundation of the project, providing the runtime systems responsible for managing game state, processing entities, handling input, and rendering the game world. Its architecture is centered around an Entity Component System (ECS) model, which separates entity identity, component data, and system behavior.

The Scene Editor provides development time functionality for creating and configuring game content. Allowing developers to import resources, create and modify objects, and arrange elements within a game world. Editor created scenes will be saved and can be loaded and interpreted by the Game Engine.

The Game Demo serves as an example application built using the framework. It demonstrates the engine's functionality through a game demo containing player interaction, enemies, and a functional gameplay loop. It will also provide a practical method of validating the engine's core capabilities.

**Components**

The ECS core manages entities, components, and systems.

The render system handles visual representation of the game world.

The core Engine systems handles the  runtime, game loop, physics systems, and resource management.

The platform services and APIs handles platform and API related functions like input handling, window management, and audio.

The game demo demonstrates the game engine through playable application. It provides a way to test the functionality of the features and how they work together.

The scene dditor provides development tools for creating and configuring game content and levels.
\
\
\
\
**Game Engine Specification**

**In scope.**

Developing a lightweight game engine designed for resource-constrained hardware. The engine will use an Entity-Component-System (ECS) architecture to manage and process game entities. It will provide a real-time rendering system using OpenGL and provide a basic visual editor for importing models, creating objects, and designing game worlds.

The engine will prioritize performance, memory efficiency, and modularity over the extensive feature set offered by general-purpose commercial game engines.

**Out of scope**

Although these features can be important in commercial game engines, we decided to exclude these features from our architectural design to better scope management and project feasibility.  

Advanced physics and collision simulation beyond the requirements of the game demo is not necessary. This would bring unnecessary bloat and development time to the game engine. 

Multiplayer networking and online services will not be added for multiple reasons. It introduces synchronization and latency requirements that would be unrelated to the ECS performance investigation. It also brings with it managing server infrastructure and online services. 

Advanced graphics features, such as ray tracing and global illumination, would increase rendering complexity and hardware requirements and demands without adding anything to the project’s objective. 

A complete animation authoring system would be outside the scope of the demonstration. 

A general-purpose scripting language would be unnecessary for a specialized game and would add substantial complexity and development time. Instead, the engine will use predefined game logic. 

Mobile and console platforms will not be supported due to this game engine being focused on desktop platforms to keep the scope manageable.  Although this will reduce cross platform support, this will reduce the requirements needed and let us focus on the primary purpose of the project. 

Full-featured asset marketplace or distribution services are unrelated to the engines’ primary purpose. This project will only support the asset importing functionality that is needed for the editor.

**Functional requirements**

FR-1. The engine needs an entity management mechanism.  When a new entity is requested, the engine shall create and return a unique entity identifier. Story #30

FR-2. When a component is assigned to or removed from an entity, the engine shall update the entity's associated component data accordingly. Story #30 

FR-3. When an ECS system executes, the engine shall process entities that possess the component types required by that system. Story #30

FR-4. When the engine is built on a supported operating system, the build system shall produce an executable for that operating system. Story #31

FR-5. When the engine initializes, the rendering system shall initialize an OpenGL rendering context using the selected supported version. Story #32

FR-6. When an entity contains the required transform and rendering components, the rendering system shall use their data to display the entity in the game window. Story #32

FR-7. When a user creates or imports objects in the visual editor, the editor shall allow those objects to be placed in and saved as part of a game world. Story #33

**Non-functional requirements**

NFR-1. The engine shall not require graphics API features newer than the minimum OpenGL version selected by the project. This will help ensure compatibility with older and constrained graphics hardware. 

NFR-2. The ECS shall organize component data to support efficient iteration over entities with matching component types. This will support the project's data-oriented design and performance objectives.

NFR-3. The engine shall minimize unnecessary dynamic memory allocations during regular gameplay updates. This reduces memory-management overhead on resource-constrained hardware.

NFR-4 The engine shall provide runtime performance measurements, including frame time and frame rate, using a repeatable benchmark workload. This allows the team to evaluate ECS performance.

**Acceptance criteria (epic level) **

Entities can be created, assigned components, queried, and removed through the engine's interface.

Automated tests demonstrate that ECS systems process eligible entities correctly and do not process removed entities.

The engine runs the demo's required simulation and rendering stages in the agreed order.

The engine builds and runs on the agreed reference configuration using the selected OpenGL version.
\
\
\
\
**Game Demo Specification**

**In scope.**

Developing a playable game demo using the custom game engine. The game will demonstrate the engine's ECS architecture, rendering capabilities, and ability to manage a large number of entities. 

The game will feature a controllable player, multiple enemy types, interactive gameplay. 

The game demo will also serve as a repeatable workload for evaluating engine performance, particularly when managing and processing large numbers of entities.

**Out of scope**

These features are not necessary to demonstrate the engine's functionality or evaluate its performance.

Online multiplayer or networking between game instances is out of scope because it would require server infrastructure. It would also bring in the variables of network latency and connection in the performance testing. It would extend the development time by requiring extra testing and debugging for testing.

Large campaigns, narrative system, and extensive level progression are out of scope since the project requires a functional gameplay experience instead of a complete game experience. Instead of spending time making extra levels and story, we can spend the time implementing gameplay mechanics necessary to demonstrate the engine.

A comprehensive inventory, crafting, or quest system. Although collecting items may be included in the gameplay loop, a comprehensive inventory and crafting system is unnecessary to show the gameplay mechanic functions.

A full game editor or user-generated content tools. Although the game demo will use the engines basic editor and development tools when necessary, it will not be a complete content creation platform for the player.

Complex storylines, dialogue systems, or cinematic sequences. These features would drastically increase the developmental effort without significantly contribution to the ECS performance evaluation that is this projects goal.

Full commercial-game features such as monetization, downloadable content, and achievement systems. This is an academic and research oriented project and not intended to be a commercially distributed game.

**Functional requirements**

FR-1. The game shall implement at least three distinct enemy types with distinguishable behaviors. Story #26

FR-2. When the player successfully attacks an enemy, the game shall update the enemy's health or state, removing the enemy from active gameplay when its health reaches zero. Stories #26, #27

FR-3. When the player collects an available item, the game shall register the collection and update the appropriate player or game state. Story #27

FR-4. When the player provides movement input, the game shall update the player's position in the corresponding direction. Story #28

FR-5. When the player selects a structure and provides a valid placement location, the game shall create the selected structure within the game world. Story #29

FR-6. When the player attempts to place a structure in an invalid location, the game shall reject the placement. Story #29

** Non-functional requirements**

NFR-1. The game shall run using the custom game engine developed for the project without relying on a separate commercial game engine. This will demonstrate the functionality of the team's engine. 

NFR-2. The game shall remain playable on the hardware specifications established as the project's low-end hardware target. This will demonstrate the engine's suitability for resource-constrained hardware. 

NFR-3. The game shall provide a repeatable gameplay scenario that can be used to evaluate performance with increasing numbers of entities. This supports the project's ECS performance evaluation.

**Acceptance criteria (epic level) **

A player can launch the demo using the documented instructions and enter the playable state.

The player can control the character using the documented input scheme.

The game displays the player and the required gameplay entities through the custom engine.

The core gameplay loop and the agreed win or loss condition can be demonstrated.

The demo can run the agreed benchmark at multiple configured entity counts.

Each benchmark run records entity count, simulation update time, and frame time.

The demo runs on the agreed reference configuration without reproducible crashes during the acceptance test.

The demo's tests and the required repository checks pass.


### Planned activities — the work items

| Issue | Type | Activity | Parent | Owner | Sprint |
|---|---|---|---|---|---|
| [#9](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/9)  | task | Window and Renderer | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32) | Isaiah | Sprint 2 |
| [#10](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/10)  | task/documentation  | Draft Introduction Background  |   | Brandon  | Sprint 1  |
| [#11](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/11)  | task/documentation  | Draft Problem & Difference  |   | Brian  | Sprint 1  |
| [#12](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/12)  | task | Fill the cover fields  |   | Brain  | Sprint 1  |
| [#16](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/16)  | task | Absract Documentation  |   | Homan  | Sprint 1  |
| [#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)  | epic | Game Engine |  | Isaiah  | Sprint 3  |
| [#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)  | epic | Game Demo |  | Isaiah  | Sprint 3  |
| [#26](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/26)  | user-story | Implement enemies  | [#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)  | Isaiah  | Sprint 3  |
| [#27](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/27)  | user-story  | Create gameplay loop  | [#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)  | Isaiah  | Sprint 3  |
| [#28](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/28)  | user-story  | Implement player inputs and interaction>  | [#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)  | Isaiah  | Sprint 3  |
| [#29](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/29)  | user-story  | Implement world building  | [#25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)  | Isaiah  | Sprint 3  |
| [#30](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/30)  | user-story  | Implement ECS architecture  | [#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)  | Isaiah  | Sprint 3  |
| [#31](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/31)  | user-story  | Demonstrate muliplatform compilation  | [#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)  | Isaiah  | Sprint 3  |
| [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)  | user-story  | Create real time render system  | [#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)  | Isaiah  | Sprint 3  |
| [#33](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/33)  | user-story  | Implement visual editor  | [#24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)  | Isaiah  | Sprint 3  |
| [#34](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/34)  | task/documentation  | Write Related Work  |   | Isaac  | Sprint 1  |
| [#35](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/35)  | task/documentation  | Write Goals and Objectives  |   | Isaiah  | Sprint 1  |
| [#36](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/36)  | task/documentation  | Write Problem Statements  |   | Brian  | Sprint 1  |
| [#40](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/40)  | task/documentation  | Revise Section 0 and 1  |   | Isaac  | Sprint 1  |
| [#44](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/44)  | documentation  | Fixing section 2 and 4  |   | Isaiah  | Sprint 2  |
| [#46](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/46)  | task  | Setting Up CMake environment  | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)  | Homan  | Sprint 2  |
| [#47](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/47)  | documentation  | System Context Diagram  |   | Isaac  | Sprint 2  |
| [#48](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/48)  | documentation  | Architecture Diagram  |   | Brandon  | Sprint 2  |
| [#49](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/49)  | documentation  | Specification Requiremnts  |   | Isaiah  | Sprint 2  |
| [#50](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/50)  | documentation  | Revise Sprint 1  |   | Isaac  | Sprint 2 |
| [#54](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/54)  | documentation  | Fixing spacing Proposal.md  |   | Isaiah  | Sprint 3  |
| [#57](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/57)  | task  | Updating environment  |   | Homan  | Sprint 3  |
| [#58](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/58)  | task  | Add choices in environment list  |   | Isaiah  | Sprint 3  |
| [#61](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/61)  | documentation  | Updating Proposal with issues  |   | Isaiah  | Sprint 3  |
| [#63](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/63)  | task  | Implement Basic ECS system  | [#30](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/30)  | Homan  | Sprint 3  |
| [#64](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/64)  | task  | Environment Folder Organization  |   | Brandon  | Sprint 3  |
| [#66](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/66)  | task  | Link SDL3 and Assimp into machine code  | [#31](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/31)  | Homan  | Sprint 3  |
| [#67](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/67)  | task  | Import ImGui and basic UI  | [#33](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/33)  | Isaac  | Sprint 3  |
| [#70](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/70)  | bug/enhancement  | Add files for implementation  |   | Homan  | Sprint 3  |
| [#74](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/74)  | task  | Section 4 Fixes  |   | Isaiah  | Sprint 3  |
| [#76](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/76)  | enhancement  | Adding C++ Prototype detection for CI  |  | Isaiah  | Sprint 3  |
| [#78](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/78)  | documentation  | Update main branch with develop branch |  | Brian  | Sprint 4  |
| [#80](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/80)  | documention  | Added system-context-diagram to section 4  |   | Isaac  | Sprint 4  |
| [#82](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/82)  | task  | Create basic mesh component functionality | [#33](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/33)  | Homan  | Sprint 4  |
| [#86](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/86)  | documention  | Prose in §1.2 proposal | | Brandon  | Sprint 4  |
| [#87](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/87)  | documention  | Prose in §4 Specs and §4 Design | | Brandon  | Sprint 4  |
| [#88](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/88)  | documention  | Prose in §4 Environment   |  | Brandon  | Sprint 4  |
| [#89](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/89)  | documention  | Prose in §4 Diagrams   |  | Brandon  | Sprint 4  |
| [#90](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/90)  | documention  | §4 Implementation Section |   | Isaac  | Sprint 4  |
| [#91](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/91)  | documention  | §5 Outcomes and §6 Timeline  |  | Brandon  | Sprint 4  |
| [#92](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/92)  | task  | Camera component and Controls  | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)  | Isaac  | Sprint 4  |
| [#93](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/93)  | task  | Scene lighting functionality  | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)  | Isaac  | Sprint 4  |
| [#94](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/94)  | documentation  | Updating READ.md for Windows Environment setup  | | Isaiah  | Sprint 4  |
| [#96](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/96)  | enhancement  | Reorganizing the Codebase and Folder Hierarchy   | | Isaiah  | Sprint 4  |
| [#97](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/97)  | task  | Texture Parser   | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)  | Isaiah  | Sprint 4  |
| [#100](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/100)  | documention  | Add Detail to §4 Introduction  |  | Brian  | Sprint 4  |
| [#101](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/101)  | task  | Implement Loop Cycle System  | [#32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32) | Isaiah  | Sprint 4  |
| [#105](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/105)  | documention  | Update to-word and link formatting  |  | Isaac  | Sprint 4  |
| [#107](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/107)  | documention  | Add §4 Loop Cycle Diagram and Prose  |  | Isaiah  | Sprint 4  |
| [#108](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/108)  | documentation | Add §7 AI Usage |  | Isaac  | Sprint 4  |

## 5. Project Outcomes

At the end of the project, there will be a game engine designed around the ECS architecture and the data oriented design. It will be specialized to be used on constrained hardware and will have tests to measure the performance on constrained hardware. It will be a working game engine that can be used to make games.

In addition, there will be a game demo meant to showcase the game engines ability to make a game and how its features can work together. It will also provide the real world performance test for constrained hardware.

## 6. Project Timeline

| Task (objective) | Milestone | Owner | Est. hours | Spring phase |
|---|---|---|---|---|
| Objective 2.1 | Implement fully fledged ECS System  | Isiah | 25 | 1st |
| Objective 2.4 | Fully fledged UI or Console Command interface | Brian | 20 | 1st |

## 7. AI Usage

ChatGPT: Assisted with outlining and brainstorming for Sections 0 and 1 of the proposal, game engine and demo design specification documents, and loop cycle diagram prose. The initial drafts of the proposal's prose and documents were written by team members and subsequently revised.

Gemini: Assisted with debugging the linking of the SDL3 and Assimp libraries and with configuring the CI YAML file to detect CMake. The team thoroughly reviewed all generated output to understand the code and ensure it met the requirements. The output was then tested to verify that it functioned correctly.

## 8. References

[1] https://docs.unity.com/en-us/engine/6000.7/manual/get-started/with-unity. Dec 13, 2026\
[2] https://docs.unity.cn/Packages/com.unity.entities%401.4/manual/concepts-ecs.html. Dec 15, 2026\
[3] https://dev.epicgames.com/documentation/unreal-engine/understanding-the-basics-of-unreal-engine. Dec 14, 2026\
[4] https://dev.epicgames.com/documentation/unreal-engine/overview-of-mass-entity-in-unreal-engine?lang=en-US. Dec 15, 2026\
[5] https://docs.godotengine.org/en/stable/getting_started/introduction/introduction_to_godot.html. Dec 14, 2026\
[6] https://docs.godotengine.org/en/latest/getting_started/introduction/godot_design_philosophy.html. Dec 14, 2026\
[7] https://docs.monogame.net/articles/tutorials/building_2d_games/01_what_is_monogame/. Dec 15, 2026\
[8] https://bevy.org/learn/quick-start/getting-started/ecs. Dec 15, 2026\
[9] https://www.flecs.dev/flecs/. Oct 11, 2026\
[10] https://github.com/skypjack/entt. Oct 11, 2026\
[11] Cox, L., Williams, B., Vickers, J., Ward, D., and Headleand, C. "Run-time Performance Comparison of Sparse-set and Archetype Entity-Component Systems." EG UK Computer Graphics and Visual Computing, 2025. https://diglib.eg.org/items/6e291ae6-e32c-4c21-a89b-021fd9986ede.