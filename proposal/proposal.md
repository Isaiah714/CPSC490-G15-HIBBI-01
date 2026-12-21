**Department of Computer Science**
**CPSC 490 Undergraduate Seminar in Computer Science — Proposal for Capstone Project**

**Group 15 — HIBBI-01** · Sponsor: independent
Authors: Padilla, Isaiah (Isaiah714), Qiu, Homan (NomMilk), Ayala, Brian (BrianTheDevGuy), Cole, Brandon (dev-b-cole), Morrell, Isaac (1mphuls3)
Date: 2026-09-22

## 0. Abstract

Game engines play an important role in modern game development by providing the systems responsible for rendering, resource management, memory handling, and the execution of game logic. However, many existing engines are designed to support a broad range of applications and platforms, which can result in significant resource requirements. This can create difficulties for developers specifically working with resource-constrained hardware. At the same time, the way a game engine organizes and processes its data can have a substantial effect on performance, particularly when a game must manage large numbers of entities simultaneously.

The proposed project is a low-level game engine built around older hardware with an Entity Component System (ECS) architecture. The engine will provide direct control over fundamental rendering and game systems while avoiding dependencies on graphics features introduced in later versions of OpenGL. The ECS will organize game data into entities, components, and systems rather than relying primarily on traditional object-oriented game objects. This approach is significant because it introduces data-oriented design and improved memory locality while operating within the limitations of an older graphics API. Implementing these systems together is non-trivial because the engine must balance compatibility, performance, memory management, and modularity without relying on modern graphics functionality.
The primary goals of the project are to develop a functional rendering system, implement an ECS capable of efficiently processing game entities, and create a way for users of the applications to create their own games. The expected outcome is a lightweight engine that uses modern architectural techniques to improve performance while maintaining support for legacy hardware. The project will also evaluate the performance and limitations of the ECS architecture approach through testing and example applications.
The remainder of this document describes the background and motivation for the project, the proposed engine architecture and technologies.

## 1. Introduction

The video game industry is the largest and most profitable entertainment industry in the world and at the very heart of it is the game engine. The large video game studios either create their own custom game engines for their own specific needs, or they use commercial game engines. There are also indie developers, of which the vast majority use these commercial game engines. Most indie developers use low-end/constrained hardware. These commercial game engines are designed to handle a wide range of needs but also come with an overhead of features that require high specs. Traditional game engines use the Object-Oriented Programming (OOP) approach which has its strengths and weaknesses. We will be making a game engine that can be run on constrained hardware and will use the Entity-Component-System (ECS). We will make a game using this game engine that will showcase its use but also test and measure the performance with a lot of the same entities. We all have a love of video games and a passion for making video games. This passion has at times required the ability to purchase higher-end hardware that would otherwise not be required for other fields of computer science. Due to this, we know many others are out there, and many might not have the means to acquire the hardware to use these commercial game engines but still want to follow their passion. The game industry historically has always pushed developers to work with the latest and most sophisticated hardware and software tools. This means that modern commercial engines can demand high amounts of computing resources in order to access their substantial capabilities. This is a barrier for students, hobbyists, and independent developers with limited budgets. Lightweight game engines and development tools can help them bypass this barrier.

A game engine is a software framework for developing and executing interactive applications. The game engine manages common tasks. They provide reusable functionality so that developers don’t have to implement every single low-level operation independently. Common responsibilities of game engines include, but aren’t limited to, rendering, audio, physics, input management, asset management, scripting, scene management, memory management, and platform abstraction. Although these are common responsibilities, not every game engine needs to do all these responsibilities and can do less or can add to this list. There are game engines that are specifically for 2D games and have no need for 3D rendering or sophisticated physics systems. Game engines only initialize subsystems when they are needed due to the fact that costs are introduced when unnecessary capabilities are added.

The importance of game engines is far more than just creating games; it sits between the hardware and the logic and manages resources. The game engine implements custom memory allocation instead of standard OS allocations so that data can be grabbed faster. It provides a unified API so that code doesn’t need to be rewritten for every specific device. It manages assets such as textures, 3D models, audio files and more. It also talks to graphics APIs to translate 3D coordinates into 2D pixels on the screen.

Although performance is important for any application, it is particularly important in game development. Games frequently operate under a real time update cycle. There exists the game loop which is the repeated process that updates the game's state and has the resulting frame rendered. A simplified and typical game loop would start with the process input such as reading a keyboard or controller input. Then updating the game states such as entities, movement, or health. Next would be the frame is rendered so it is prepared and displayed in the current game world. This game loop is continuously repeated for every entity in the game while the game is running. If there are thousands of entities, the game engine needs to process all those entities every frame which can be a significant load. This game loop needs to be completed in an amount of time to maintain consistent frame rates or suffer frame drops that are extremely noticeable to players. An example would be that in order to keep 60 frames per second, which is the go to benchmark for gamers and game developers, the time available per frame is 16.67 milliseconds. 

Due to the vast number of features commercial game engines have and tasks they are built to do and the traditional engine architecture of OOD, it introduces a bloat of features and hardware requirements that most users don’t need. These requirements include modern high-end CPUs, large amounts of ram capacity and memory bandwidth, dedicated GPUs, and large hard drive space. In object-oriented design, a game object contains properties and behaviors such as position, velocity, health, collision behavior that are grouped inside an object or class. This approach does provide advantages such as encapsulation, inheritance, polymorphism. Along with these advantages, it does bring along challenges as the number and complexity of game objects increase. One challenge would be that code can be harder to maintain when one object directly depends on other objects so if a developer modifies one part of the game, then they are required to make changes elsewhere. Another would be inheritance hierarchies can become increasingly complicated. Lastly would be data locality and the reduction of CPU cache efficiency. Object oriented commonly either stores objects separately or organizes them through pointers. If a system needs to process something across thousands of objects, it needs to jump between different memory locations in order to access those properties.

In order to reduce the time required to access data that is frequently needed, processors use several levels of cache memory. The hierarchy starts with the smallest and fastest level and with each level the amount increases while the speed decreases. In general, the hierarchy is L1 cache, L2 cache, L3 cache, and RAM. The CPU checks to see if the data it’s requesting is in the first hierarchy and if not then it checks the next level and so on. Spatial locality is the tendency for programs to access memory locations near recently accessed locations. There are different ways of organizing entities. There is the Array of Structures (AoS) where each entity contains all of its own data. There is also Structure of Arrays (SoA) where the same type of data is grouped together. If the system only needs to update a single data type like position, in AoS the engine would need to load data types of entities that are needed while SoA can just go to the position array and iterate through the array. This reduces unnecessary memory traffic and improves cache utilization. Constrained hardware may have limited memory bandwidth or smaller caches and would be impacted more by inefficient memory access patterns.

Entity-Component System architecture uses the Data-Oriented Design (DOD) instead of the OOD which is traditionally used in game engines. This architecture pattern for video games structures code DOD. While the traditional OOP approach has every entity in the world as an object, DOD separates data from logic. DOD just uses IDs and pure data structs. Same type components are stored contiguously and the system logic loops through the arrays sequentially. This helps with lowering hardware requirements. In a game world, entities represent individual objects. In ECS, they are represented by an identifier so the game engine can associate different components with it instead of large objects containing all of its own properties as seen in OOP. Components are data associated with entities. In ECS the game engine combines components to represent entities. This allows different types of entities to share components without needing to belong to the same inheritance hierarchy. Systems are what contain the logic that process component combinations in entities separating the logic from the data that it operates on. Examples would be the movement system which is for entities with a position and velocity component or the collision system which is for an entity with collision and position components. ECS architecture can process groups of entities based on their data requirements and can improve composability and reduce dependencies compared to inheritance heavy implementations such as OOP.

As game simulations become more complex, the performance of the architecture used to represent and update the game objects within those simulations becomes an important design choice in developing a game. This is especially relevant as the number of entities simulated increases. A single entity may only perform trivial calculations, like updating position, state, AI, or health, when scaled up into the hundreds or thousands, that becomes tons of data the CPU needs to read from and write to every frame. Different game types have different amounts of workloads placed on them . Puzzle games and platformers would have less of a work load compared to strategy or roguelike games due to the amount of entities that need to be updated repeatedly and tracked. As the number of entities in the game are increased, the workload and performance impact grows. 

These performance considerations are specifically relevant on resource constrained hardware, where limited processing and memory resources can make inefficient data access and computations more apparent. Although modern hardware can compensate for inefficient implementations through pure processing power, not all systems have this level of computational headroom. Understanding how software architecture affects performance under these constraints is important to understand game development and the broader study of data oriented design.

Constrained hardware can be old hardware but doesn’t necessarily have to be. Constrained hardware are computing systems which have limited resources compared to conventional desktop systems. Examples would be the CPU having fewer processing cores or less processing capacity, having less RAM capacity, lack of dedicated GPU so relying on an integrated GPU, limited storage capacity or slower storage devices, and thermal limitations. A handheld gaming device, portable gaming PC’s, or single board computer can be modern and still be constrained hardware. Game developers need to make sure their game runs within their target devices' available resources.

The project aims to analyze the performance of an Entity Component System (ECS) architecture when used for an entity dense game running on constrained hardware. Rather than a general purpose game engine, the project will implement a small specialized engine designed to support a single game project, which will act as a controlled environment where a large number of entities could be simulated and the performance can be measured and compared.

The benefits associated with ECS and Data Oriented Design are dependent on the specific workload and implementation of ECS. An architecture that performs well for one type of application or on one type of hardware may provide less benefit under different conditions. The project attempts to measure and evaluate the performance of ECS under an entity heavy game workload, in order to provide insight into when ECS architecture is beneficial and when its advantages may not be significant. Performance measuring measures a metric to test the workloads. Different metrics test different aspects such as FPS for overall rendering performance, CPU utilization for the CPU workload, Cache misses to see memory access efficiency, as well as many other metrics.

General purpose game engines have the advantage and benefit of flexibility due to trying to support every possible use case, but it also has the drawback of adding complexity to itself. There is also software abstraction where a developer writes software without having to know every hardware detail. General purpose game engines try to support many different rendering backends and have a higher amount of abstraction to increase portability. Specialized engines focus on a smaller set of requirements that are directly needed for its targeted task or use as well as avoid unnecessary amounts of abstraction but at the cost of flexibility and portability.

Our project approach differs from general purpose and commercial game engines because it aims to prioritize controlled performance over functionality breadth. While those commercial engines need to implement all functions necessary to support many types of games, platforms, and even other non-gamer, our engine will implement only the systems needed to support our game and workload. This allows us to focus on the ECS architecture itself, in order to maintain and measure performance levels necessary for resource constrained hardware conditions. The final product will consist of a functional game which functions as a demonstration and repeatable workload to benchmark and analyze the performance of ECS architecture.

As for the game, we plan to create a game that would take advantage of our game engine and showcase its full potential. One of the main types of games that can take advantage of our ECS based game engine are games with lots of entities, like enemies.

The game we plan to make is a Hack ‘n’ slash type of game, which will take advantage of our ECS capabilities to allow for many enemies on the screen with minimal impact to performance, even if you are on a constrained system. For our ideas we took inspiration from games like “Vampire Survivors” and “Don’t starve”. Our game will be a 2.5D Top Down view game, meaning The style will be a mix of 3D and 2D elements. The game is also going to have roguelike and survival game mechanics where the player must survive against waves of enemies by building defenses and fighting off the monsters that attack you. You must try to survive as long as possible, getting stronger along the way. As you progress, you will find better and better loot, but also have to fight tougher and tougher enemies. When you inevitably die, it's game over and you must start all over again from the first wave. We aim to have a dark and eerie look that gives players a creepy vibe. We will have enemies in our game like skeletons. We plan to create at least 3 enemies, each one being stronger than the last. These enemies will prove to be a challenge to the player as their count increases each wave.

Our game will take advantage of our game engine by using its ECS capabilities by allowing for large entity counts. This will help create an interesting gameplay loop where each wave adds more and more enemies to challenge the player, while keeping high performance that would be missing in other game engines.This game would be able to showcase the full capabilities of our game engine and the ECS oriented design, allowing for use in constrained systems and higher performance for modern systems.

With our game engine and our game, we would have successfully built an ECS based Game Engine along with a Game demo to showcase the capabilities of our Game Engine.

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

General purpose engines such as Unity, Unreal Engine, and Godot support a wide range of many game genres and development workflows. Their features include rendering, physics, scripting, assets, scene editing, audio, networking, and more. This allows developers to move from implementation to a complete application without assembling a full ecosystem from scratch, and detailed documentation, editor and profiling tools, and community resources reduce the effort needed to diagnose problems and utilize the built in systems. These advantages can be valuable for commercial teams with art pipelines, platform requirements, and frequent collaboration, in order to speed up development [1], [3], [6].

However, a general purpose feature set can also bring resource and architectural costs. A small game project might only use a few of a given engine's features, but its build may still include large libraries or require a distribution with substantial tooling and runtime dependencies. Developers also have to adopt the engine specific conventions, even if a simpler model would fit their project well or better. Wide support and large feature sets can improve accessibility for developers, but it comes with the tradeoff of architectural flexibility and it does not guarantee memory management and performance optimizations necessary for every use case.

Our engine instead targets older, resource constrained x86 processors and provides the main systems needed to create a game. This narrower scope makes memory bandwidth, CPU cache capacity, processing time, and storage constraints an optimization focus for our engine. Developers can integrate the systems their applications need without repeatedly navigating or disabling a large number of built in features. Advanced networking, animation, complex 3D scene management, and large asset pipelines may need to be implemented by the developer or integrated through an external library, but the project prioritizes compatibility and performance over a wide feature set while implementing enough infrastructure to avoid requiring a developer to design every low level subsystem.

Unity and Unreal Engine also both include ECS systems, Unity has it's DOTS system, while Unreal Engine provides the MassEntity framework. These systems support mass processing of entities and benefit from large professional design and engineering resources. Unity combines ECS concepts with a traditional component based object workflow and an extensive editor, whereas Unreal separates MassEntity systems from the broader UObject and Actor framework used in the core engine by default. However, these systems are built on top of an existing framework, which means the workflow may not be ideal for a project specifically centered around ECS, like an engine with ECS architecture integrated fully into its central systems might [2], [4].

Godot provides another open source alternative to the major commercial engines. It uses a scene and node model in which reusable objects form a visual hierarchy and attach scripts or built in components [6]. This model is easy to understand and is effective for scene composition, level organization, and small games. Inheritance, composition, and signal based communication can make individual behaviors clear. For data oriented processing however, the node hierarchy may require a system to traverse scene owned objects rather than iterate contiguous arrays of one component type. Although Godot is lighter and more accessible than engines such as Unreal, it remains a general purpose tool with a scene system, editor, scripting environment, renderers, and a broad API [5].

Bevy Engine is the closest comparison to our proposed engine because it is also ECS focused. Bevy provides 2D and 3D rendering, scene management, assets, animation, audio, and external plugins for additional workflows. These features show how ECS can form the foundation of a complete engine rather than remain an additional library. Bevy's ecosystem also reduces implementation work, but it is written in Rust and uses an ECS and plugin model that may require developers to learn conventions different from those in C++ game development [8]. C++ makes our implementation more accessible to developers familiar with established game engines and low level graphics APIs, but it also places more responsibility on the project implementation to enforce memory safety and consistent component lifecycles.

MonoGame is more of a middle ground between a game development framework and a complete commercial engine. It provides developers with graphics, input, audio, content loading, and cross platform runtime functionality, while leaving scene structure and application architecture to the developer. This code first system gives developers flexibility and avoids a strict engine wide model, making it useful for developers who want design and architectural control without implementing graphics APIs and resource management. MonoGame does not include a complete ECS or scene editor, so developers must implement those features themselves or use a third party library [7].

Our engine aims to provide a more integrated C++ foundation for a constrained hardware project. ECS behavior, rendering, input, resource loading, update loops, and lightweight scene tooling will use common entity data instead of operating individually on object classes directly. The project combines the control of a low level framework with a small set of engine systems that make ECS directly usable by developers creating a game. This provides more structure than MonoGame while remaining more flexible than Unity or Unreal Engine.

ECS libraries such as Flecs and EnTT provide detailed component storage and system processing for developers creating custom engines or other projects. Flecs uses an archetype ECS implementation and provides a detailed API for entities, components, queries, relationships, and system scheduling. EnTT uses a sparse set implementation and provides a lightweight API for entity and component management. Both libraries offer more implementation work than a first party ECS could provide in this project's timeframe, but ECS alone does not provide rendering, input, assets, a window, a complete update loop, or editor infrastructure. Developers must integrate and maintain these services on their own to create a game [9], [10].

This integration is especially important when third party systems impose incompatible ownership or lifecycle rules. For example, a renderer may load a mesh before the ECS creates the entity that references it, or a resource manager may retain textures longer than the ECS retains the components that use them. A custom engine can define these relationships strictly within its code and allow systems to share entity identifiers and component APIs. This approach may be less flexible than combining independent libraries because a change to one storage or rendering policy can affect several modules. Our project reduces that work for the developers by combining sparse set ECS storage with the foundational systems needed to develop and run their game projects, while retaining system boundaries where possible so that storage, rendering, and resource management remain stable.

Flecs uses an Archetypes based ECS model, while EnTT, like our engine, uses a sparse set implementation. Archetypes group entities that share the same component combinations into tables, where component columns can be iterated in contiguous memory [9], [10]. This layout performs well for systems that process many entities with identical archetypes and makes cross archetype queries straightforward. However, changing an entity's components can move it from one archetype table to another, copy its component values, and update table storage. Frequent insertion or removal can therefore introduce movement or fragmentation overhead, depending on the workload and implementation [11].

A Sparse Set implementation gives each component type a dense component array and a sparse array indexed by entity ID. The dense array contains only active component instances, so a movement system can iterate position and velocity components without examining unrelated entities or empty component entries. The sparse array provides direct entity to dense index lookup, allowing component insertion and removal to update only the affected component type. When a component is removed, the dense array can swap the final component into the removed position to maintain contiguity. This swap may affect component order, but it avoids moving an entire entity and all of its unrelated component data between archetype tables [11].

Sparse sets provide predictable operations for component lookup and iteration. Individual component types remain contiguous in memory, although an entity with multiple components may require the CPU to read several dense arrays. A system can improve cache locality by iterating one component type and retrieving only the other types required for that operation. This layout is less complex to implement than a full archetype system, making it practical for the project timeline while still supporting entity heavy games. Sparse Sets are not inherently faster in every case, Archetypes may benefit workloads dominated by a small number of stable component combinations, while sparse sets may be better for varied combinations or frequent component changes [11].

### 1.2 Problem Statements

| Problem | Addressed by |
|---|---|
| P1 Giving the developers an idea of the core features in the proposed game development framework can be challenging, particularly when showcasing its rendering capabilities, interactive gameplay, and world creation features. A functional demo is needed to validate the framework's usability, demonstrate its performance, and illustrate what developers can achieve in our proposed engine. | Game Demo ([epic: #25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)) |
| P2 Developers looking for lightweight adaptable game development frameworks face trade-offs with lower level tools that may require substantial custom implementation and comprehensive game engines that provide more functionality than necessary for a project. This creates a need for a framework that supports efficient game development, cross platform compatibility, flexible rendering, and accessible world creation | Game Engine ([epic: #24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)) |

**P1 – Game Demo**

Describing what the features are and the functionality of them in a game engine doesn’t demonstrate that they can work together and how they do so. As systems and features are added and that number increases, complexity is added that cannot always be identified by looking at individual features. Also, doing technical demonstrations may prove that certain features work but doesn’t demonstrate that they can be used to complete a complete game. In addition, showing the features of a game engine does not demonstrate the ECS architecture at work or the performance under realistic conditions.

A game demo solves these problems. A functioning game provides a way to demonstrate how different features and components integrate and interact with each other. It shows that the game engine can be used for its intended purpose and provides enough functionally to support a development workflow. It also shows the ECS in action and provides a more realistic workload since a game requires more than just displaying objects since entities must be able to interact with each other. This requires multiple systems to process and modify entity data. This realistic workload that is shown in the game also provides one for measuring performance.

**P2 – Game Engine**

General purpose game engines can introduce complexity and resource limitations due to being designed to support a wide range of games and development workflow. There are developers that may not need all the features that come along with the complexity and resource limitations. These developers might have hardware limitations such as CPU, RAM, Memory bandwidth and cache, GPU, and storage. The CPU handles the game logic, updates the entities, and processes the inputs; its workload increases as the number of entities increases which lower powered CPUs will struggle with. Limited RAM can restrict the complexity and size of games that can be developed. GPU limitations, such as integrated graphics that share system memory with the CPU, can restrict the type of rendering workloads and complexity rendering techniques that those hardware can use. Traditional object oriented design approaches seen in commercial game engines have drawbacks such as inefficient memory access patterns when processing large amounts of entities that impact constrained hardware.

Our game engine hopes to solve those problems. Our specialized game engine hopes to provide the features that are suited for the specific task. It also will use the ECS architecture  and Data Oriented Design to improve data locality and unnecessary memory access to help with constrained hardware.


## 2. Goals and Objectives

- **Goal 1: Game Demo** [Epic: #25](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/25)
  - Objective 1.1: Implement at least 3 enemies for players to interact with [Story: #26](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/26)
  - Objective 1.2: Create a fun gameplay loop by eliminating enemies and/or collecting items [Story: #27](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/27)
  - Objective 1.3: Implement player movement and action inputs and level interaction [Story: #28](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/28)
  - Objective 1.4: Design world map and implement building system for players to build walls and other useful buildings [Story: #29](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/29)
- **Goal 2: Game Engine** [Epic: #24](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/24)
  - Objective 2.1: Implement ECS architecture for the engine. [Story: #30](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/30)
  - Objective 2.2: Demonstrate multiplatform compilation for at least Mac, Windows, and Linux. [Story: #31](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/31)
  - Objective 2.3: Create an adaptable real time render system. [Story: #32](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/32)
  - Objective 2.4: Implement a visual editor to import models, create objects, and design the game world. [Story: #33](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/33)

## 3. Proposed Approaches
### 3.1 Architecture: Entity Component System (ECS) and Data-Oriented Design

We decided to build the engine on an Entity Component System (ECS), which applies a strategy called Data-Oriented Design (DOD). The alternative we considered was Object-Oriented Programming (OOP), which is the most common approach in game development and is used by many established engines such as Unity and Unreal until recently.

In a typical OOP engine, each game object (a player, an enemy, a projectile) is a class instance that bundles its own data and behavior. These objects are usually allocated separately on the heap, so their data ends up scattered across memory. When the engine updates every enemy's position, the CPU must jump between unrelated memory locations, and many of the bytes it loads (health, AI state, sprite handles) aren't needed for that operation.

DOD reverses this. In an ECS:

- **Entities** are lightweight IDs.
- **Components** are plain data structs (e.g., `Position`, `Velocity`, `Sprite`).
- **Systems** are functions that iterate over all components of a given type.

Components of the same type are stored contiguously, ideally in a structure-of-arrays layout. A movement system can therefore stream through every `Position` and `Velocity` in one linear pass. This matters because modern CPUs fetch memory in cache lines (typically 64 bytes) and rely on hardware prefetching for sequential access. Contiguous data means each fetched cache line is full of useful data, and the prefetcher can load the next one before the CPU asks for it. Scattered data causes cache misses, where the CPU stalls for hundreds of cycles waiting on main memory. Since main memory latency is far higher than cache latency, avoiding these misses is often the biggest performance win available in a game loop.

Secondary benefits of ECS include:

- **Composition over inheritance:** new behavior comes from combining components rather than building deep class hierarchies.
- **Easier parallelism:** systems declare which components they read and write, so non-conflicting systems can run on separate threads.
- **Predictable performance:** memory access patterns are simple, which makes profiling and benchmarking cleaner.

The trade-off is that ECS code can be less intuitive for developers used to OOP, and some one-off game logic is more awkward to express. We accept this cost because performance is the primary goal of this engine.

### 3.2 Graphics API: OpenGL 3.3 as the Minimum Version

We settled on OpenGL 3.3 (Core Profile) as the minimum supported version. It was released in 2010, and its feature set maps to the "DirectX 10-class" GPUs that were available from roughly 2006 onward, so it covers a wide range of older hardware while still providing a modern rendering model.

We initially considered OpenGL 2.1, which would have reached even older devices. We rejected it for two reasons:

1. **Fixed-function pipeline:** Although OpenGL 2.1 included custom shaders, many of its functions center on fixed-function calls for lighting, transforms, and texturing. Building a modern rendering pipeline on top of it would be tedious and would require many workarounds.
2. **Limited performance benefit:** supporting extremely old hardware would not meaningfully improve accessibility
OpenGL 3.3 requires programmable shaders. Instead of calling separate functions for each operation, we write GLSL shader programs that perform transformation, lighting, and texturing in a single GPU pass. It also provides features that fit our DOD approach well:

- **Vertex Array Objects (VAOs):** store vertex layout state, reducing per-draw setup calls.
- **Uniform Buffer Objects (UBOs):** share data across shaders efficiently.
- **Instanced rendering:** draw thousands of similar objects (e.g., sprites or particles) in one call, mapping naturally to ECS component arrays.
- **Framebuffer Objects (FBOs):** enable post-processing and render-to-texture effects.

We chose 3.3 rather than something newer (4.5, or Vulkan) because newer APIs would exclude older machines and add complexity beyond what our game demo needs.

### 3.3 Scope: A Demo-Driven, Purpose-Built Engine

We decided the engine will be tailored to our game demo rather than designed as a general-purpose tool. The demo serves two purposes: it gives us a real workload to evaluate the engine's performance, and it lets us verify our benchmarks against measurable results (e.g., frame time, entity count at a stable frame rate, and cache-miss rates).

Building to a concrete target keeps us from adding speculative features. Every subsystem exists because the demo needs it, which keeps the codebase small and focused on efficiency. We considered a general-purpose engine in the style of Unity or Unreal, but those engines carry significant overhead from editors, scripting layers, asset pipelines, and many features a given game never uses. That bloat conflicts with our core goal of building an efficient engine.

### 3.4 Sample Hardware

The following hardware illustrates the range we intend to support and benchmark on. All GPUs listed support OpenGL 3.3.

| Tier | CPU | GPU | RAM | Purpose |
|---|---|---|---|---|
| **Low-end integrated** | Intel Core i3/i5 (Sandy Bridge or newer) | 8 GB | Represent budget laptops and office machines |
| **Mainstream** | Intel Core i5-8400 or AMD Ryzen 5 3600 | NVIDIA GTX 1060 or AMD RX 580 | 16 GB | Primary development and benchmarking target |
| **Modern** | AMD Ryzen 7 5800X or Apple M1 | NVIDIA RTX 3060 or integrated Apple GPU | 16 GB+ | Test scaling on current hardware |

These are the sample hardware we’re aiming for with the engine.

## 4. Required Environment, Resources, and Planned Activities
### Environment & Resources
Framework: OpenGL 3.3

OpenGL is a cross-platform graphics API used to communicate with computer graphics hardware. Rendering systems in a game engine are responsible for taking information about a game world and converting it into an image that is displayed on a screen. This information can be entities position, textures, lighting, geometry, and camera information. OpenGL provides the functionality needed to perform the rendering system process. It also provides an interface for communicating with the GPU and performing operations.

We chose OpenGL 3.3 specifically because it is the oldest version that supports modern features where we can implement the rendering pipeline less tedious by supporting programmable graphics pipeline through shaders. Older graphic APIs have rendering operations handled through predefined functionality. This is not the case with more modern OpenGL versions which use shaders that control how vertices are transformed and how pixels are shaded and developers just write the shaders. It also features instanced rendering which reduces overhead associated with individual draw calls by allowing multiple geometry instances to be drawn using shared geometry data. This is very relevant in entity dense games since it helps optimize them.

There are two main alternatives that we decided not to go with. They are DirectX12 and Vulkan. DirectX12 offers a low-level graphics API and allows control over GPU operations. We decided against it because it is a more demanding implementation and resource management model and because it is primarily associated with Windows. Vulkan offers a modern low level graphics API with GPU resource management. It also introduces far more implementation complexity than we felt was needed for this project, so we decided against that one as well. We felt that OpenGL 3.3 offers a balance between control over the rendering pipeline and implementation complexity. Due to having less complexity, we can dedicate more development time to the ECS architecture. In addition, unlike DirectX 12, it is also cross platform which supports different operating systems. 

Language: C++26 - Have all latest features available and use them when helpful

We chose C++ since it allows us to control how data is stored and allocated, which is important for ECS and Data Oriented Design. C++ allows us to reduce allocation overhead and improve memory locality. Due to it being compiled into native machine code and providing opportunities for optimization at compile time, it will allow us to avoid unnecessary runtime overhead. This will be helpful for constrained hardware with limited CPU and memory budgets. C++ also allows us to implement the Data Oriented Design. We decided on the C++ 26 version, it will allow us to take advantage of newer language features where compiler support permits.

Alternative languages were C and C#. C provides very low level control along with minimal runtime overhead but it also requires more manual management. C# has a strong development environment and ecosystem but has the disadvantage of runtime and garbage collection.

Build Tool: CMake - versions 3.3-4.0, is going to be used to build the project

CMake is a cross-platform build-system generation tool that is used to configure software projects and generate build files. It allows us to generate build files for different development environments and build systems. This means we can just define the project structure and build requirements in a file instead of specifying manually how every source file should be compiled and linked. This is useful since game engines contain multiple independent parts and it will become increasingly difficult to manually compile and link each source file.

We chose CMake over alternatives such as Visual Studio project files, Bazel, and Meson. We decided against Visual studio because it’s less convenient for cross-platform development. Bazel seemed overly complex for this project. We decided against Meson because CMake seemed to have a better C++ ecosystem and higher lever configuration system than Meson. 

Libraries...
GLM (OpenGL Mathematics)

GLM is a mathematics library that is designed to work with OpenGL and graphics applications. Computer graphics have many mathematical types and operations commonly used that are essential for a game engine. Nearly every subsystem in a game engine needs to perform mathematical calculations. GLM provides these mathematical types and operations such as vectors, transformations, matrices, quaternions, interpolation, and projection. This gives us the ability to call mathematical operations without having to manually do calculations. This will reduce the possibility of introducing mathematical errors.

There are a few other alternatives. DirectXMath does have a similar functionality, but it’s mostly designed for Microsoft’s graphics ecosystem. Eigen is very powerful but seemed to have far more functionality than our focused project requires. We also had the option of implementing our own custom vectors and matrix classes, but we quickly decided against that since it would increase the time for development and testing. GLM provides the functionality and integration with OpenGL we require in a library.


Glad - provides pointers to the OpenGL framework

We needed a function loader and we decided on GLAD. GLAD generates and provides function declaration and loaded function pointers used to allow access to the OpenGL functions since not all functions are available to all programs. That access depends on the operating system, graphics driver, and OpenGL implementation so without GLAD we would need to deal with platform specific methods to use OpenGL function pointers. GLAD provides access to them while reducing complexity and increasing portability.

There is one other alternative that we considered and that was GLEW (OpenGL Extension Wrangler Library). It provides access to OpenGL functions. We decided to go with GLAD over Glew because it allows us to generate a loader for a specific OpenGL version and extension. 

SDL3 (Simple DirectMedia Layer) - Handle player input, window events, and audio

SDL3 is a cross-platform development library that provides functionality for interacting with operating systems and hardware. Game development has functionality that is necessary for running a game but isn’t directly tied to the game’s internal logic which SDL3 handles. The game engine needs to interact both with the player and parts of the computer it is running on such as window events, input, audio, and more. SDL3 allows us to not have to implement separate operating system specific functionality and keep API consistent.

The alternatives included GLFW and SFML. GLFW is focused on windows and input but less so when it comes to audio. SFML provides graphics, audio, and input but would give us less control over our own renderer.

Assimp (Open Asset Import Library) - To be able to load in assets

Assimp is an asset importing library designed to import 3D models and their associated data from various asset formats. Assets from external software, such as 3D modeling applications, need to be converted into a format the game engine can understand and use which Assimp does for us. Without a way to import 3D models using an asset import library, we would need to implement separate parsers for every model format we want to support since different 3D modeling software files use different formats.

Alternative asset importing libraries are gITF, FBX SDX, or OBJ only loaders. We decided against gIFT, even though it has a strong ecosystem and is modern, because it is very specialized and limits the formats our engine can import. FBX SDK does provide support for Autodesk but introduces dependencies on that ecosystem in which licensing is expensive. An OBJ only loader is simple, but it also limits the formats and asset information that would be available to our engine. 

stb_image

We need a way for our game engine to load textures and apply them onto 3D models and stb_image provides that way. It is a lightweight image loading library. It will convert image files that aren’t immediately usable into raw pixel data so that it can be used by OpenGL. It supports common image formats such as PNG, JPEG, GIF, BMP, and TGA. 

Alternatives to stb_image are FreeImage and SDL_image. FeeImage is larger and does provide lots of image format support. SDL_image is an extension library for SDL which we already use. We decided to go with stb_image over the alternatives since it is relatively small and easy to integrate and it allows us to control when image decoding happens and how that data is stored and uploaded. 

### Implementation

The current prototype is a foundation for the proposed engine. It shows the major layers of the engine systems, including platform and window creation, a basic ECS system, an OpenGL renderer, model importing, an orbit camera, basic editor, a runtime loop, and an executable ECS test. The prototype C++ code establishes a core that later engine systems can reuse and build on.

The build is managed by CMake and currently requires C++26 ([task: #66](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/66)). CMake creates a static `EngineCore` library from the files within `prototype/engine` and links it into two executables:
- `run` is an interactive application. It creates the window, loads a scene, executes the loop, renders entities, and presents the Dear ImGui interface.
- `test_engine_components` is a focused executable test for entity and component operations.

The CMake configuration first searches for SDL3, Assimp, and ImGui installed on the host system. If one of those dependencies is not available, it obtains the matching dependency with CMake `FetchContent` and builds it with the project. Fetching SDL3, Assimp, and ImGui makes an initial build more convenient for a range of development machines, while a host installed package can still satisfy the build. The project also links platform specific OpenGL libraries and threading support for Windows and Linux.

During startup, `prototype/main.cpp` creates an entity manager and component manager, initializes SDL3 and an OpenGL 3.3 core context, creates a resizable window, enables depth testing, and loads the vertex and fragment shader source files from `prototype/assets/shaders`. The `Window` module owns window and GLAD setup, and GLAD loads OpenGL function pointers that are not guaranteed to be exposed by the operating system. This separates platform-sensitive setup from the rest of the engine.

The shader module reads two shader source files for the vertex and fragment shaders, compiles each stage, and reports its compiler diagnostic if compilation fails. It then links the compiled stages into one shader program and deletes the intermediate stage objects. If loading or linking fails, startup cannot safely proceed with an incomplete program. At shutdown, the application destroys ImGui, releases the OpenGL context and SDL window, and calls SDL quit routines.

The ECS foundation is provided by `EntityManager` and `ComponentManager` ([task: #63](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/63)). A `uint32_t` entity identifier represents an entity, `EntityManager::CreateEntity` returns a new identifier and advances an internal counter, so a deleted or no longer used identifier is never reused in the current prototype.

The component manager maintains a type indexed collection of component pools. There is one typed pool for `Transform`, `Mesh`, `Camera`, and each other component type. `AddComponent` creates component data for an entity in the appropriate pool without replacing an existing component of the same type, `GetComponent` performs a typed lookup, `HasComponent` reports whether an entity has that component type, and `GetEntitiesWith<T1, T2, ...>` returns entities that contain every requested component ([task: #63](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/63)). The manager therefore allows systems to describe their dependencies explicitly. For example, rendering selects entities containing both `Transform` and `Mesh`, while camera processing selects entities containing camera, active-camera, orbit-camera, and transform components.

The current components cover the needs of the prototype:
- `Transform` stores position, Euler rotation, and scale as separate numeric fields.
- `Mesh` references imported vertex/index data, stores OpenGL VAO/VBO/EBO identifiers, and stores a component color.
- `Camera` stores the view matrix, projection matrix, field of view, and near/far planes.
- `OrbitCamera` stores the target point, distance, yaw, pitch, zoom limits, panning/orbit state, and input sensitivities.
- `ActiveCamera` marks the camera entity that should be used for rendering.

This storage is more extensible than giving each entity a fixed class inheritance hierarchy. The prototype can associate the four camera components with one entity, while another entity can remain a transform and mesh object. Future systems can implement velocity, health, collision bounds, enemy state, item state, or player tag components in isolation, and be added to the engine without significantly restructuring the core engine functions, rendering, or touching other systems.

The `ModelLoader` implementation uses Assimp to import a model and convert it into renderable mesh data ([task: #82](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/82)). On first load, the loader requests triangulated faces, generated normals, joined identical vertices, and flipped UV coordinates. It traverses all meshes in the imported scene, combines their positions and normals into a contiguous vertex array, offsets each face index for the combined mesh, and caches the resulting vertex and index arrays in a dictionary keyed by file path.

The cache prevents a repeated model import for every entity that uses the same asset. A newly inserted entity can reference the cached mesh data, although the prototype currently creates separate OpenGL VAO, VBO, and EBO identifiers for every mesh component. `SetupMesh` uploads the interleaved layout, containing three position and three normal components which form triangle faces, to the GPU and creates the vertex attribute pointers for the shader. `DrawMesh` builds a model matrix from the entity transform, obtains the active camera's view and projection matrices, and uploads the model, view, projection, color, and light position uniform values. The result is drawn with indexed `GL_TRIANGLES` against the depth buffer.

The initial scene initializes a grid of 100 fish entities in `prototype/main.cpp`. Each entity is given `Transform` and `Mesh` components and is assigned a random component color. The grid is a repeatable, moderately high entity count workload that verifies ECS querying and rendering together. The grid also gives a visual baseline for future work on instancing or batched object data submission, which can improve performance. This entity count can be easily modified by changing an integer variable, and the program can then be rebuilt and run to test the performance across different, increasing entity counts. While this is not a playable game as of yet, it gives a baseline which can be tested as we continue to work on the foundations of the engine to later build on for the game demo.

The vertex shader forwards world space positions and normals to the fragment shader. The fragment shader receives a fixed light position, ambient intensity, and a diffuse Lambert term. The normal is normalized before the diffuse dot product is calculated, and the resulting ambient and diffuse value is multiplied by the entity's component color. This demonstrates lighting from a small, controlled shader rather than an engine wide lighting system.

Dear ImGui provides the prototype's integrated editor interface ([task: #67](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/67)). It is initialized with both the SDL3 and OpenGL3 backends. The main menu bar serves as the editor shell and provides three pieces of state:

- The **Insert** menu can create a new entity and attach `Transform` and `Mesh` components. The action currently loads the fish model and uses a red component color.
- The **Manipulate** menu has a slider for choosing a transform and mesh entity and three numeric drag controls for position, rotation, and scale. Dragging a value updates the entity's transform component directly, so the next frame uses the modified model matrix.
- The right side of the menu bar displays the live ImGui frame rate measurement.

ImGui is given the SDL event stream before scene systems process input. The loop checks `WantCaptureMouse` and prevents ImGui captured pointer state from unintentionally driving orbit camera controls. This is a necessary distinction between interface interaction and viewport interaction. The editor also does not yet provide scene save/load, entity deletion, component addition/removal, a hierarchy view, an asset browser, or undo/redo. These operations are the missing integration work between the ECS core and a complete scene editor.

The camera uses ECS components together with an orbit camera system ([task: #92](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/92)). The `Camera` component holds projection settings, the `OrbitCamera` component holds its controlled state, `ActiveCamera` marks the camera for rendering, and `Transform` stores the camera position updated by the system. SDL mouse events update the camera state, holding left click and moving the mouse changes the yaw and pitch, holding right click and moving the mouse pans the target in a direction derived from the camera forward and right vectors, and scrolling up or down moves the camera closer to or further away from the target position, while respecting the configured minimum and maximum zoom. Pitch is clamped to prevent gimbal lock and stops the camera from flipping past completely vertical.

On each frame, the orbit camera system obtains the drawable pixel size from SDL, validates it, derives a position from spherical yaw/pitch coordinates around the target, updates the camera transform, and recomputes both the view matrix and perspective projection matrix. The renderer uses the resulting matrices through the active camera component and passes it to the vertex shader to project the mesh vertices to match the camera data. This keeps camera behavior in ECS state and leaves a clear path for multiple or switchable camera entities.

The runtime uses one coordinated loop cycle in `LoopCycle::loop` ([task: #101](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/101)). It defines an explicit order for each frame:

1. Synchronize Time: Measure elapsed milliseconds with the SDL clock and convert them to seconds. Clamp a frame's delta to 250 milliseconds so a pause or stall does not create an extremely large simulation catch up workload.
2. Process input: Poll SDL events, route them through ImGui, process quit and Escape actions, and provide scene input to the orbit-camera system.
3. Run Fixed Simulation: Accumulate frame time and execute simulation updates at a fixed time interval. Fixed steps make rotation and future movement or physics updates independent of rendering framerate changes.
4. Check Collision State: The prototype calls placeholder collision stages but does not detect or resolve contacts as of yet.
5. Render: Update the camera, set the OpenGL viewport, clear color and depth buffers, find all transform and mesh entities, draw them, render ImGui, and swap the SDL window.

The fixed simulation rotates every transform and mesh entity by a time based x, y, and z update. It demonstrates accumulator behavior and makes motion progress at a consistent simulation rate not tied to framerate ([task: #101](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/101)).

The prototype test executable creates an entity manager and component manager, adds `Transform` components to multiple entities, reads components back, verifies the existence of a component, and retrieves all entities containing `Transform`. These checks cover the basic operations used by the visual prototype. The test currently reports pass/fail text through `std::cout` and `std::cerr`.

### Diagrams

This section describes the engine through seventeen diagrams. They move from the outside in: the first three place the engine in its environment and show how its modules depend on each other, figures 4 to 8 describe the ECS core, the system scheduler and the game loop, figures 9 to 12 describe data, assets and rendering, figures 13 to 15 describe the animation, camera and tilemap features, and Figures 16 and 17 describe the scene editor and the benchmarking plan. Each diagram contains an explanation of each system. Eight more figures (18 to 25) appear in the four design sections that follow, where the storage, render loop, editor, and data model are specified in detail.

The diagrams show the end goal of each design of the engine. Each diagram explanation will tell you what our prototype has currently implemented.
| Figure | File | Covers |
|---|---|---|
| 1 | `system-context-diagram.png` | The engine and its external actors and devices |
| 2 | `architecture.png` | Layered architecture of editor, engine, demo, and platform |
| 3 | `module-dependencies.png` | Allowed dependencies between code modules |
| 4 | `ecs-core-classes.png` | Classes of the ECS core |
| 5 | `sparse-set-lifecycle.png` | Component pool memory layout and entity lifecycle |
| 6 | `system-scheduler.png` | System phases, ordering, and read/write access |
| 7 | `loop_cycle.png` | Fixed-timestep game loop |
| 8 | `input-pipeline.png` | Input from SDL events to systems |
| 9 | `component-catalog.png` | All planned component types |
| 10 | `asset-manager.png` | Asset loading, caching, and handles |
| 11 | `render-pipeline.png` | Render stages from ECS data to the screen |
| 12 | `instanced-rendering.png` | Instanced draw path |
| 13 | `animation.png` | Animation nodes and skeletal animation |
| 14 | `cameras.png` | Perspective, orbit, and isometric cameras |
| 15 | `tilemap.png` | Tilemap data, rendering, collision, and editing |
| 16 | `scene-editor.png` | Scene editor panels and scene save/load |
| 17 | `benchmarking.png` | Performance measurement |

#### 1. System Context

![System Context Diagram](../docs/design/diagrams/system-context-diagram.png)

*Figure 1 - System context of the proposed game engine framework. The diagram shows the engine, the game demo, and the scene editor, how users interact with it, files, and devices they exchange data with.*

The system context diagram treats the engine as a single box and shows everything outside it. The ECS Game Engine sits at the center because every other element either feeds it or consumes its output.

Two people interact with the system. The Developer uses the Scene Editor to create different environments like placing entities, painting tiles, and building animations. The player plays the game demo through input devices. The two roles are separate in the diagram because the editor and the game have different needs, and the engine has to serve both.

Data enters the engine from four places. Input Devices like keyboard and mouse deliver events through SDL3. Assets + Files supply models, textures, and shaders. Scene Files hold levels saved by the editor, which the engine loads and interprets. The Low-End OS + Hardware supplies operating system services and also imposes limits on memory, CPU, and GPU capability; its arrow points both ways because the engine must query and respect those limits. The Scene Editor embeds the engine runtime so that the developer sees exactly what the engine will draw, and the ECS Game Demo uses the engine through API calls and receives events back from it.

The engine sends two kinds of output. Render commands go to the Display + GPU through OpenGL 3.3, and audio commands go to the Audio Device through SDL3.

#### 2. Layered Architecture

![Architecture Diagram](../docs/design/diagrams/architecture.png)

*Figure 2 - High-level architecture. The Scene Editor and Game Demo sit above the Game Engine, which in turn sits on the platform services provided by SDL3.*

The architecture diagram opens up the engine box from Figure 1. It is arranged in layers, and each layer only uses the layer below it.

The Game Engine has four groups of subsystems:

- ECS Core holds the Entity Manager, the Component Pools, Views and Queries, the System Scheduler, the Command Buffer with its Event Queue, and the Component Registry. Entities are identifiers, components are plain data stored in pools, and systems are functions run by the scheduler. Figures 4 to 6 describe this group in detail.
- Core Engine Systems are the systems that ship with the engine: the fixed-timestep Game Loop, Input, Transform/Hierarchy, Collision, Animation, Camera, and Tilemap systems.
- Render System extracts visible objects from the ECS, sorts and batches them, draws them with the Instanced Renderer, and talks to OpenGL 3.3 through the Graphics Backend (Glad loads the function pointers).
- Resource Management loads models with Assimp, images with stb_image, and shaders, and caches them in the Asset Manager.

The Game Demo uses the engine's public API. Its Gameplay Systems are ECS systems registered with the scheduler. Its Game Content holds level data, entities, and the game UI.

The Scene Editor is a development-time tool. Its panels (hierarchy, inspector, asset browser, tile palette, animation timeline) work on the same registry the game uses, and its Scene Serializer writes files that the engine interprets at runtime.

Platform Services (SDL3) provide the window and OpenGL context, audio output, hardware input, and the high-resolution clock. The engine reads from and sends to these services; nothing above the engine touches SDL directly except through the engine.

#### 3. Module Dependencies

![Module Dependency Diagram](../docs/design/diagrams/module-dependencies.png)

*Figure 3 - Allowed dependencies between code modules. Arrows point from a module to the module it depends on. Dashed ellipses are third-party libraries.*

The module diagram turns the layers of Figure 2 into rules for the source tree, so the CMake targets can enforce them. The engine is built as one library made of five modules, and the editor and the game demo are separate executables that link against it.

- components hold pure data structures and depend only on GLM. Because components contain no behavior, any module can include them.
- ecs_core holds entities, pools, views, and the scheduler. It does not know about any specific component type.
- resources wraps Assimp and stb_image behind the Asset Manager and needs the platform layer for OpenGL access.
- renderer depends on ecs_core, components, and resources.
- core_systems depends on ecs_core, components, and the platform layer.
- editor and game_demo` depend on the engine, and the editor also depends on Dear ImGui.

The key rule is that dependencies point downward only. The engine never includes editor or game code. This keeps the runtime pretty smooth for constrained hardware, because a shipped game does not carry editor code, and it keeps the engine reusable for games other than the demo.

Our current prototype keeps components, renderer, and systems in separate folders, but ModelLoader currently mixes asset loading, GPU upload, and drawing, and the ImGui interface.

#### 4. ECS Core Classes

![ECS Core Class Diagram](../docs/design/diagrams/ecs-core-classes.png)

*Figure 4 - Classes of the ECS core. Filled diamonds mean ownership, dashed arrows mean use, and the hollow arrow means implementation of an interface.*

This diagram defines the classes that make up the ECS and how they relate.

Entity is a 32-bit integer split into a 20-bit index and a 12-bit generation. The index selects a slot and the generation counts how many times that slot has been reused. EntityManager issues entities, keeps one generation counter per slot, and recycles destroyed slots through a free list. IsAlive(e) compares the handle's generation with the stored one, so a stale handle to a destroyed entity is detected instead of silently pointing at a new object.

ComponentPool stores all components of one type in a sparse set (more detail in Figure 5). It implements the small interface IComponentPool, which lets the Registry hold pools of different types in one map and still remove an entity's components when it is destroyed.

The Registry is the single entry point for game code. It owns the EntityManager, all pools, and a store of resources such as the input state and the event queues. Its operations are creating and destroying entities, adding, removing, and getting components, creating a View, and fetching a resource.

A View iterates every entity that has all the listed components. It walks the smallest of the pools involved and checks the others and it supports an exclude filter. Views hand systems direct references into dense arrays, so a system does not build a temporary list on every call.

The CommandBuffer records structural changes (create, destroy, add, and remove) while systems run and applies them at the sync points between phases. This avoids changing a pool while a view is iterating it. EventQueue carries one-frame messages such as collision events from the system that detects them to the systems that react.

The ComponentRegistry is a reflection table. For each component type it stores a name and functions to add, remove, serialize, and draw an inspector for it. The editor's inspector and the scene serializer are written once against this table instead of once per component.

The SystemScheduler owns the systems and runs them by phase (more detail in Figure 6). Each System declares which components it reads and writes.

Our prototype's EntityManager can only create entities, ComponentManager stores components in std::unordered_map, and GetEntitiesWith builds a new vector on every call. There is no destroy, remove, generation check, command buffer, event queue, or reflection table yet.

#### 5. Sparse-Set Layout and Entity Lifecycle

![Sparse-Set Pool and Entity Lifecycle](../docs/design/diagrams/sparse-set-lifecycle.png)

*Figure 5 - Left side is the memory layout of one component pool. The right side is the state an entity slot moves through.*

The left half shows how one pool stores its data. A pool contains three arrays. The sparse array is indexed by entity index and holds the position of that entity's component, or an empty marker. The entities array lists which entities have a component, and the data array holds the components themselves in the same order. In the example, entities 1, 3, and 4 have a Transform; sparse[4] is 1, so entity 4's Transform is denseData[1].

This layout gives constant-time lookup and, more importantly, iteration without gaps. A system that updates positions walks data from the first element to the last, so the CPU reads consecutive memory and the cache is used well. This is the structure-of-arrays access pattern that Section 1 argues for. Removing a component moves the last element into the freed slot and shortens the array, so the data stays packed.

The right half shows the lifecycle of an entity slot. A slot starts Free. Create() takes a free index and makes the entity Alive. Destroy(e) does not remove anything immediately. It records the request in the command buffer, so the slot is Pending destroyed while systems may still be iterating. At the next sync point Flush() removes all of the entity's components from every pool, increments the slot's generation, and returns the index to the free list.

Incrementing the generation is what makes stale handles safe. If code keeps an old copy of an entity and its slot is later reused, the old handle carries the old generation and fails.

Our prototype stores components in a hash map keyed by entity, which spreads data across memory and does not guarantee iteration order.

#### 6. System Scheduler

![System Scheduler Diagram](../docs/design/diagrams/system-scheduler.png)

*Figure 6 - The scheduler's phases, sync points, and the read/write access declared by each system.*

The scheduler decides when each system runs. Systems are registered with a phase and optional ordering constraints (runAfter, runBefore). At startup the scheduler sorts the systems of each phase so that every constraint is satisfied, and it reports an error if constraints form a cycle or name a system that does not exist.

A frame runs the phases in this order:

1. Input reads SDL events and updates the input state.
2. FixedUpdate runs gameplay and collision at a constant step. It runs zero, one, or several times per    frame depending on how much time has accumulated.
3. Update runs once per frame for work that follows real time: animation and camera systems.
4. PreRender computes world matrices and prepares data for drawing.
5. Render draws the scene and the editor interface.

Between phases the scheduler flushes the command buffer. Entities spawned or destroyed during one phase take effect before the next begins.

Each system also declares the components it reads and writes. The table in the figure shows the planned declarations. For example, the collision system reads Transform and Tilemap and writes Collider, while the animation system writes Transform and Animator. The scheduler uses these declarations in three ways. It can check that a system does not write a component outside its declared set, it can verify that ordering constraints cover every write-before-read dependency, and it leaves room to run systems with disjoint access on different threads later. The first version is single-threaded, since the target is hardware constrained and the declarations cost almost nothing to include.

The scheduler also keeps a timer and an enable flag per system. The timers feed the profiler and the benchmarking (more detail in Figure 17), and the flags let the editor pause gameplay systems while a developer edits a scene.

There is no scheduler yet. main.cpp calls the orbit camera system, a rotation loop, and the draw loop directly in a fixed order.

#### 7. Game Loop

![Loop Cycle Diagram](../docs/design/diagrams/loop_cycle.png)

*Figure 7 - The fixed-timestep game loop. The simulation advances in constant steps while rendering happens once per frame.*

The loop has four main steps, shown with the same colors as the earlier loop diagram.

1. Synchronize Time - The engine reads the operating system's high-resolution clock and computes how long the last frame took. That time is clamped to a maximum of 0.25 seconds, so a stall (a window drag or a breakpoint) does not trigger a long burst of catch-up steps. The clamped time is added to an accumulator.

2. Input Processing - All pending SDL events are polled and passed through the input pipeline (more detail in Figure 8). Quit and resize requests are handled here.

3. Fixed Simulation - While the accumulator holds at least one fixed step (for example 1/60 second), the FixedUpdate phase runs once and the accumulator shrinks by one step. Gameplay systems move entities, then collision runs. Collision detection tests overlap between colliders and against solid tiles; if an overlap is found, Collision update resolves it and emits a collision event, and if none is found the step continues unchanged. Because this branch is inside the step, collision runs on every step.

After the steps, the Update and PreRender phases run once, using the leftover accumulator divided by the step size as an interpolation factor so that rendering stays smooth between simulation steps.

4. Frame Rendering - Visible objects are sorted, batched, and drawn, the editor or game UI is drawn on top, and the buffers are swapped with vertical sync.

Fixed steps matter because physics and gameplay produce the same results on fast and slow machines. A computer that renders at 30 frames per second runs two simulation steps per frame, and one that renders at 144 frames per second runs a step only on some frames, but the simulated game is identical.

Our prototype loop in main.cpp uses a variable delta time taken from SDL_GetTicks(), which has millisecond resolution, and has no accumulator, frame clamp, or collision step.

#### 8. Input Pipeline

![Input Pipeline Diagram](../docs/design/diagrams/input-pipeline.png)

*Figure 8 - How an SDL event becomes data that systems read.*

Input is converted from events into data so that systems read the current state instead of reacting to callbacks.

Each SDL event first goes to ImGui. If the interface wants the mouse or keyboard, the event is consumed by the UI and the scene does not see it. One exception keeps the camera from sticking. The mouse button releases and mouse motion are still forwarded, so releasing a button over a panel ends a drag that began in the viewport.

Events that pass the gate go through the Input Mapper, which turns them into records of keys, buttons, motion, and wheel movement. Window events such as quit and resize take a separate path to the game loop.

The mapper updates the InputState resource. InputStates update these components like Keys currently down, keys pressed or released this frame, mouse position and movement, mouse buttons, wheel movement, and whether the UI captured the mouse or keyboard. Camera systems, gameplay systems, and editor tools read it.

FixedUpdate may run zero times on a fast frame, "pressed" and "released" flags are used. They stay set until a fixed step has read them, so a short key tap is never lost. Movement deltas and wheel values are cleared once per frame.

Our prototype captures mouse events, the escape key to exit the application. There is no shared input state.

#### 9. Component Catalog

![Component Catalog](../docs/design/diagrams/component-catalog.png)

*Figure 9 - The planned component types. Dashed arrows show which components work together.*

Components are plain data structures with no behavior. Grouping them shows how features are built by combining them.

1. Spatial - Transform stores position, a rotation quaternion, scale, and a cached world matrix with a dirty flag. Parents (the parent and the previous and next sibling) and Children (the first child and a count) form a hierarchy so objects can be attached to each other, which the scene tree and animation nodes rely on.
2. Rendering - MeshRenderer holds handles to a mesh and a material instead of raw pointers and OpenGL ids, so many entities can share one mesh. Material holds the shader, albedo texture, and color. Light holds light settings.
3. Camera - Camera holds the projection type (perspective or orthographic), the clipping planes, and the cached view and projection matrices. OrbitCamera and IsometricCamera are controllers that write to it, and ActiveCamera is a tag marking the camera in use.
4. Animation - Animator points to a clip and stores playback time, speed, and loop state. Skeleton holds the bone data used for skinned meshes.
5. Tilemap - Tilemap references a tileset and a tilemap data record that holds the chunks of tile ids (more detail in Figure 15).
6. Physics - Collider stores half extents, layer, and mask. Velocity stores linear velocity.
7. Gameplay - Player, Enemy, Health, and Spawner are small components that the demo's systems act on. Tags such as Player contain no data, so they cost almost nothing.
8. Editor and scene - Name and Selected support the hierarchy panel and are not needed in a shipped game. PersistentId gives an entity a stable 64-bit identity that survives saving, loading, and undoing, and EditorOnly marks entities such as the editor camera that are never saved. Field-level detail for every component is in the Data Model section.

An entity's type is determined by which components it has. A player is Transform, MeshRenderer, Collider, Velocity, Health, and Player. A static wall is only Transform, MeshRenderer, and Collider. Adding an Animator to either gives it animation without changing any other code.

Our prototype has Transform, Mesh, Camera, OrbitCamera, and ActiveCamera. Mesh will be replaced by MeshRenderer plus Material, and the rest of the catalog is new.

#### 10. Asset Manager and Handles

![Asset Manager Diagram](../docs/design/diagrams/asset-manager.png)

*Figure 10 - How files become shared, cached resources referenced by handles.*

Assets are files on disk: models, images, shaders, animation clips, and scenes. Each type has a loader. **Assimp** imports models (triangulating faces, generating normals, joining identical vertices, flipping UVs, and limiting bone weights), stb_image decodes image files to pixels, the Shader Loader compiles and links GLSL and checks for errors, and a Clip/Scene Parser reads the engine's own text formats.

The AssetManager sits in front of the loaders. It remembers each loaded path, so asking for the same model twice returns the same result, and it keeps reference counts so resources can be released when a scene changes. In the editor it can reload an asset that has changed on disk.

Loaded data goes into stores, which are arrays of runtime resources. The store arrays are the MeshStore, TextureStore, ShaderStore, and the ClipStore.

The manager returns a Handle, a small value with an index and a generation, like an entity id. Components store only handles: a MeshRenderer holds a mesh handle, a Material holds a texture and shader handle, an Animator holds a clip handle. This keeps components small and copyable, lets hundreds of entities share one mesh, and makes it possible to detect a handle to a released asset.

Our prototype ModelLoader already caches imported vertex data by path in modelDictionary, but LoadModel still calls SetupMesh for every entity, so each of the 100 entities in the prototype creates its own buffers for the same model and the buffers are never deleted. The MeshStore fixes this.

#### 11. Render Pipeline

![Render Pipeline Diagram](../docs/design/diagrams/render-pipeline.png)

*Figure 11 - The render stages, from ECS data to the displayed frame.*

The render system reads ECS data and never changes it. Each frame passes through six stages.

1. Extract. A view over entities with a Transform and a MeshRenderer is performed, objects outside the camera's view volume are skipped, and one RenderItem is written per visible entity. Each item holds a sort key, the model matrix, and the color. Gathering the data first means the later stages work on a contiguous list instead of looking up components repeatedly.
2. Sort and Batch. The items with the same mesh and material become batches.
3. Upload. The camera's view, projection, and the light are written once per frame into a uniform buffer shared by all draws. Each batch's per-instance data is written into an instance buffer.
4. Draw. Each batch is drawn with one instanced call (more detail in Figure 12). A batch of one item has an instance count of 1, so the renderer needs only one shader path. Tilemap chunks draw their tiles as instanced quads (more detail in Figure 15).
5. UI pass. Dear ImGui draws the editor panels or the game's own UI on top.
6. Present. The window buffers are swapped with vertical sync.

The renderer also records counters such as items submitted, batches, draw calls, instances, and bytes uploaded. The benchmarking uses them to show how rendering cost changes with entity count.

Our prototype draws every entity separately inside ModelLoader::DrawMesh, which re-uploads the camera matrices and the light position for every draw call (about 500 uniform uploads per frame for 100 entities). The end goal design from this diagram will replace our current implementation. We decided to implement this specification to show a demo as soon as possible.

#### 12. Instanced Rendering

![Instanced Rendering Diagram](../docs/design/diagrams/instanced-rendering.png)

*Figure 12 - The per-entity draw path in the prototype (left side) and the instanced path (right side).*

Instanced rendering draws many copies of one mesh with a single call. OpenGL 3.3 supports it, and it is one of the reasons the project chose that version.

On the left is the prototype. 100 entities each own a copy of the same fish model in GPU memory, and the CPU issues 100 draw calls, each preceded by uniform uploads. Draw call overhead in the driver is a well known cost, and it grows with the entity count, which is the metric this project cares about.

On the right is the target. All 100 entities share one MeshHandle and MaterialHandle, so there is one vertex array and buffer set in the MeshStore. The batcher gathers each instance's model matrix and color from the contiguous pools into one instance buffer and uploads it with a single call.

The vertex array describes two kinds of attributes. Position, normal, and texture coordinates change per vertex (attribute divisor 0). The model matrix, which occupies four attribute slots, and the color change per instance. A single glDrawElementsInstanced call then draws all instances, and the vertex shader reads the model matrix from its per-instance attribute. The projection and view matrices come from the shared camera uniform buffer.

The expected result is one draw call and one buffer upload in place of 100 of each, and one copy of the mesh in GPU memory in place of 100. On a machine with an integrated GPU, where the CPU and driver are often the bottleneck, this is the largest rendering improvement available at OpenGL 3.3.

#### 13. Animation

![Animation Diagram](../docs/design/diagrams/animation.png)

*Figure 13 - Animation nodes, the clip data they play, and the two animation tiers.*

Animation is built from an Animator component, which acts as the animation node. A developer adds an Animator to any entity, from a single cube to a full imported model, picks a clip, and the entity animates. The Animator animates its own entity and its descendants, matching clip channels to entities by node name.

A clip is an asset made of channels. Each channel targets a node or bone and stores keyframes for position, rotation, and scale.

Each frame, in the Update phase, the AnimationSystem does the following for every entity with an Animator:

1. Advance time. Add the frame time multiplied by the speed. Looping clips wrap around, and one-shot clips clamp to the end and stop.
2. Sample the channels. Find the two keyframes around the current time and interpolate between them, linearly for position and scale and spherically for rotation.
3. Apply the result.

The two tiers cover basic and complex meshes:

- Tier 1. transform animation, writes the sampled values into the Transform of each target entity. It covers rotating pickups, bobbing items, doors, and models made of several parts. It needs only the Animator and the hierarchy.
- Tier 2. skeletal animation applies when the mesh has a Skeleton. The system computes each bone's pose, walks the bone hierarchy to get global poses, multiplies by the inverse bind matrices, and stores the result in the skeleton's bone palette (64 bones by default). The renderer uploads the palette to a uniform buffer and the vertex shader blends each vertex between up to four bones using the bone ids and weights imported by Assimp.

After the animation system runs, the TransformSystem in the PreRender phase recomputes world matrices for any entity whose transform changed.

In the editor, the animation timeline panel lets the developer attach an Animator to the selected entity, choose a clip, scrub through it, and record keyframes into a new clip.

Our prototype has no animation. Its test loop rotates meshes directly in main.cpp.

#### 14. Cameras

![Camera Diagram](../docs/design/diagrams/cameras.png)

*Figure 14 - The shared Camera component, the orbit and isometric controllers, and mouse picking.*

All cameras share one Camera component that stores the projection type, the clipping planes, and the view and projection matrices. The renderer only needs this component, so it works with any camera type. Controllers decide how the matrices are produced.

The OrbitCamera stores a target point, a distance, and yaw and pitch angles. Dragging with the left mouse button orbits, dragging with the right button pans the target, and the wheel zooms. It builds a perspective projection and is intended for free viewing in the editor.

The IsometricCamera provides the top-down view for the game. It uses an orthographic projection, so objects keep the same size regardless of distance, which is what tile-based isometric games need. The viewing angles are fixed. Panning moves the target, and the wheel changes the size of the orthographic box instead of the camera distance.

Exactly one entity holds the ActiveCamera tag. Switching cameras moves the tag through the command buffer between phases, so the renderer never sees two active cameras.

The active camera's matrices go into the per-frame camera uniform buffer (more detail in Figure 11). They are also used for mouse picking where the cursor position is turned into a ray with the inverse of the projection and view, and the ray is intersected with the ground plane or with entity bounds. Entity selection, gizmos, and the tile brush (more detail in Figure 15) all use picking.

#### 15. Tilemap

![Tilemap Diagram](../docs/design/diagrams/tilemap.png)

*Figure 15 - Tilemap data model, rendering, collision, and editing.*

The tilemap lets developers build levels by painting tiles. The central design choice is that tiles are data, not entities. A 200 by 200 map would be 40,000 entities if every tile were one, which would add overhead for little benefit. Instead, a map is stored as chunks of tile ids.

A Tileset asset holds a texture loaded with stb_image, the tile size, and flags for each tile type such as solid or walkable. A Tilemap component is placed on a layer entity that also has a Transform so a level can have several layers (ground, walls, decoration) and each can be moved or hidden. The component refers through a handle to the map's chunk data which is kept in a tilemap store so that the component stays a small plain struct. That data maps chunk coordinates to chunks. A chunk is a 16 by 16 array of 16-bit tile ids, with a flag and a GPU buffer. A 200 by 200 map is about 170 chunks.

Rendering - Handles chunks that change and rebuilds them during runtime. The tilemap system writes one instance per non-empty tile (position and rectangle) into the chunk's buffer. The render system then draws each visible chunk with one instanced call over a shared quad.

Collision - A world position converts to a tile coordinate by dividing by the tile size. The collision system finds the chunk, reads the tile, and checks the tileset's solid flag. This lookup is constant time and needs no collider entity per wall.

Editing - The developer picks a tile in the palette and a brush (paint, erase, rectangle, or flood fill). The isometric camera's picking ray hits the ground plane, and the hit point becomes a tile coordinate. Each change is a SetTileCommand that writes the tile, marks the chunk, and goes onto the undo history. The serializer stores chunks as rows of tile ids in the scene file.

#### 16. Scene Editor

![Scene Editor Diagram](../docs/design/diagrams/scene-editor.png)

*Figure 16 - Editor panels, editor core, and the scene save and load flows.*

The scene editor is built with Dear ImGui and works directly on the engine's registry.

Panels - The Hierarchy shows entities as a tree using the Parent and Children components and supports drag-and-drop reparenting. The Inspector lists the selected entity's components and lets the developer edit them. The Asset Browser lists models, textures, scenes, and clips on disk, which keeps file storage separate from the entity tree. The Viewport shows the scene and handles picking and gizmos. The Tile Palette and Animation Timeline support Figures 14 and 15. The Profiler shows the per-system timers from the scheduler. A toolbar provides New, Open, Save, Play, and Stop.

Editor core - Selection tracks the selected entities. Command History records each edit as a command (create, delete, set component, reparent, set tile) with undo and redo, so every panel gets undo for free. The ComponentRegistry from Figure 4 lets the inspector and serializer handle any component type without special case code. Play Mode snapshots the scene, runs the game systems, and restores the snapshot when Stop is pressed.

Saving - The serializer iterates the alive entities, asks the ComponentRegistry to serialize each component, and writes a text .scene file with a version header, the entities, their components, and asset paths. A readable text format keeps scenes easy to review in version control and requires no additional library.

Loading - The loader parses the file and creates entities, recording a map from the ids stored in the file to the newly created entities. It adds each stored component through the ComponentRegistry, then remaps Parent references with the map and resolves asset paths to handles through the AssetManager. The remapping step is needed because entity ids are not stable between runs.

Our prototype's editor is a menu bar with an Insert menu, a Manipulate menu for one entity's Transform, and an FPS counter. The selected id is a local variable reset every frame, and the "Target ID" indexes a list built from hash-map iteration order, so it does not reliably identify an entity.

#### 17. Benchmarking and Profiling

![Benchmarking Diagram](../docs/design/diagrams/benchmarking.png)

*Figure 17 - The plan for measuring ECS performance on constrained hardware.*

The project's purpose is to measure how an ECS performs on constrained hardware, so measurement is designed into the engine instead of added at the end.

A benchmark starts from a scenario configuration. The entity count (for example 1,000, 5,000, 10,000, and 50,000), the entity mix and tile count, a random seed, the numbers of warm-up and measured frames, and the variant under test. The seed makes every run create the same world, so results are comparable.

Running the scene with the benchmark system runs a fixed number of measured frames with vertical sync off.

Four kinds of metrics are collected inside the engine: frame time and FPS, per system time from the scheduler timers, renderer counters (draw calls, instances, bytes uploaded), and memory use (pool sizes and entity count).

Our prototype shows only a live FPS counter in the editor menu bar. The timers, counters, and logging above are new work.


### Specs and Design Documents

The design documents record the decisions shown in the diagrams. Each one contains the figures it covers, the responsibilities of each element, the interfaces between elements, and the assumptions and open questions the team must settle. The specifications state what the engine and the demo must do and how that will be checked. Stories marked "to be created" are new work items that the revised design adds and that still need GitHub issues.

| Document | Kind | Covers | Issues |
|---|---|---|---|
| docs/design/system-context-diagram.md | design | system context diagram and external interfaces | #47 |
| docs/design/architecture.md | design | layered architecture and module dependencies | #48 |
| docs/specs/game-engine.md | specification | game engine requirements | #49 |
| docs/specs/game-demo.md | specification | game demo requirements | #49 |

\
\
**System Context Design**

**System Context**

The ECS Game Engine is the central system (Figure 1). It handles entity-component-system management and scheduling, rendering, asset management, input processing, and audio output. It is the only part of the project that talks to the operating system and hardware.

The Scene Editor is the tool the developer uses to author content. It embeds the engine runtime, so the developer sees exactly what the engine will draw, and it saves scenes as files the engine can load.

The ECS Game Demo uses the engine's APIs to implement gameplay and demonstrate engine functionality. It registers its own systems and components with the engine and receives events back from it.

Two people use the system. The Developer designs scenes, tiles, animations, and game code. The Player plays the game demo.

**Components**

The Low-End OS + Hardware is the constrained platform that is the target of the project. The engine must work within its memory, CPU, and GPU limits and uses its services through SDL3.

Assets + Files are the models, textures, and shaders loaded from disk. Models are imported with Assimp and images are decoded with stb_image. Efficient loading and sharing of assets is required to avoid unnecessary memory use.

Scene Files are the saved levels. They are written by the editor and loaded by the engine, so the file format is the contract between the two.

Input Devices are the keyboard and mouse the player uses. SDL3 delivers their events to the engine.

Display + GPU is the graphics hardware. The engine sends it draw calls, buffers, and shaders through OpenGL 3.3.

Audio Device is the sound hardware. The engine sends it basic playback commands through SDL3.

**Architecture Design**

The proposed project consists of two primary components, the Game Engine and the Game Demo, as well as an Editor application for the engine (Figure 2). These form a lightweight game engine framework that gives developers the core foundation to develop games.

The Game Engine is the foundation of the project. It provides the runtime systems that manage game state, process entities, handle input, and render the game world. Its architecture is centered on an Entity Component System that separates entity identity, component data, and system behavior.

The Scene Editor provides development-time functionality for creating and configuring game content. It lets developers import resources, create and modify objects, paint tilemaps, and attach animations. Scenes created in the editor are saved and loaded by the engine.

The Game Demo is an example application built on the engine. It demonstrates the engine through player interaction, enemies, and a gameplay loop, and it provides the workload for validating and measuring the engine.

**Components**

The ECS core manages entities, components, and systems. It contains the entity manager with generational ids, component pools stored as sparse sets, views for querying entities, the system scheduler, the command buffer and event queue, and the component registry that supports the editor and scene files.

The core engine systems provide the runtime behavior shipped with the engine: the fixed-timestep game loop, input, transform and hierarchy, collision, animation, camera, and tilemap systems.

The render system extracts visible objects from the ECS, sorts and batches them, and draws them using instanced rendering through the OpenGL graphics backend.

Resource management loads, caches, and shares assets through the asset manager, using Assimp, stb_image, and the shader manager.

The platform services and APIs (SDL3) handle window and context creation, hardware input, audio output, and the high-resolution clock.

The game demo contains the gameplay systems (player controller, enemy behavior, enemy waves, building system) and the game content (level data, entity archetypes, game UI). It demonstrates the engine and tests how its features work together.

The scene editor provides the panels and tools for creating and configuring content: hierarchy, inspector, asset browser, tile palette, animation timeline, undo and redo, and the scene serializer.

**Game Engine Specification**

**In scope.**

Developing a lightweight game engine designed for resource-constrained hardware. The engine will use an Entity-Component-System (ECS) architecture to manage and process game entities. It will provide a real-time rendering system using OpenGL and provide a basic visual editor for importing models, creating objects, and designing game worlds.

The engine will prioritize performance, memory efficiency, and modularity over the extensive feature set offered by general-purpose commercial game engines.

The engine includes the following features, each shown in the design diagrams:

- An ECS with generational entity ids, sparse-set component pools, a command buffer, an event queue, and a system scheduler with phases, ordering constraints, and read/write declarations (Figures 4 to 6).
- A fixed-timestep game loop and an input pipeline that works with the editor interface (Figures 7 and 8).
- An asset manager that loads models with Assimp, images with stb_image, and shaders, and shares them through handles (Figure 10).
- A render pipeline with instanced rendering (Figures 11 and 12).
- Perspective orbit and orthographic isometric cameras (Figure 14).
- Basic animation: keyframe clips played by an Animator component on any entity, and skeletal playback for skinned meshes (Figure 13).
- Chunked tilemaps that users can paint, render, and use for collision (Figure 15).
- A scene editor with a hierarchy, inspector, asset browser, tile palette, undo and redo, play mode, and scene saving and loading (Figure 16).
- Basic collision detection between axis-aligned colliders and against solid tiles, and basic sound playback through SDL3.
- Built-in profiling and a repeatable benchmark mode (Figure 17).

**Out of scope**

Although these features can be important in commercial game engines, we decided to exclude these features from our architectural design to better scope management and project feasibility.  

Advanced physics and collision simulation beyond the requirements of the game demo is not necessary. This would bring unnecessary bloat and development time to the game engine. 

Multiplayer networking and online services will not be added for multiple reasons. It introduces synchronization and latency requirements that would be unrelated to the ECS performance investigation. It also brings with it managing server infrastructure and online services. 

Advanced graphics features, such as ray tracing and global illumination, would increase rendering complexity and hardware requirements and demands without adding anything to the project’s objective. 

A complete animation authoring system would be outside the scope of the demonstration. The engine plays keyframe and skeletal clips and the editor provides a basic timeline, but curve editors, blend trees, animation state graphs, and inverse kinematics are not included. 

A general-purpose scripting language would be unnecessary for a specialized game and would add substantial complexity and development time. Instead, the engine will use predefined game logic. 

Mobile and console platforms will not be supported due to this game engine being focused on desktop platforms to keep the scope manageable.  Although this will reduce cross platform support, this will reduce the requirements needed and let us focus on the primary purpose of the project. 

Full-featured asset marketplace or distribution services are unrelated to the engines’ primary purpose. This project will only support the asset importing functionality that is needed for the editor.

Multithreaded system execution is out of scope for the first version. The scheduler runs systems on one thread; the read/write declarations are included so that parallel execution could be added later.

Advanced editor features such as prefabs, nested scenes, visual scripting, and collaborative editing are out of scope. The editor covers the workflow needed to build the demo's levels.

Advanced tile features such as animated tiles, automatic tile blending, and non-grid maps are out of scope.

**Functional requirements**

FR-1. The engine needs an entity management mechanism.  When a new entity is requested, the engine creates and returns a unique entity identifier. Story #30

FR-2. When a component is assigned to or removed from an entity, the engine updates the entity's associated component data accordingly. Story #30 

FR-3. When an ECS system executes, the engine processes entities that possess the component types required by that system. Story #30

FR-4. When the engine is built on a supported operating system, the build system produces an executable for that operating system. Story #31

FR-5. When the engine initializes, the rendering system initializes an OpenGL rendering context using the selected supported version. Story #32

FR-6. When an entity contains the required transform and rendering components, the rendering system uses their data to display the entity in the game window. Story #32

FR-7. When a user creates or imports objects in the visual editor, the editor allows those objects to be placed in and saved as part of a game world. Story #33

FR-8. When an entity is destroyed, the engine removes all of its components and invalidates its identifier, so that a retained copy of the old identifier is detected as stale and never refers to a later entity that reuses the same slot. Story #30

FR-9. When a frame is executed, the engine runs the registered systems in phase order (input, fixed update, update, pre-render, render), respect each system's declared ordering constraints, apply queued entity and component changes between phases, and report an error if the constraints cannot be satisfied. Story #30

FR-10. When the game loop runs, the engine advances the simulation in fixed time steps from an accumulator, independent of the rendering frame rate, and limits the time accumulated in one frame. The input system makes the current input state available to systems, including presses and releases that occur between fixed steps. Issue #101

FR-11. When an entity has a parent, the engine computes its world transform from the parent's world transform and its own local transform. Story #30

FR-12. When an asset is requested by path, the asset manager loads it once, returns a handle, and reuses the same loaded asset for later requests, so that entities sharing a model share one copy of its mesh data on the GPU. Story #32

FR-13. When several visible entities share the same mesh and material, the rendering system draws them with one instanced draw call. Story #32

FR-14. When a camera is marked active, the rendering system uses its matrices. The engine supports a perspective orbit camera and an orthographic isometric camera, and exactly one camera is active at a time. Stories #32, #92

FR-15. When an entity has an Animator component, the animation system advances its clip and applies the result to the entity's transform or, for a skinned mesh, to its skeleton. The editor allows an Animator to be attached to any entity. Story #32

FR-16. When a tilemap is present, the engine stores it as chunks of tile identifiers, renders it, treats tiles flagged as solid as obstacles for collision, and the editor allows tiles to be painted and erased. Stories #32, #33

FR-17. When the fixed update runs, the collision system detects overlaps between colliders and between colliders and solid tiles, and emits a collision event for each overlap found. Story #30

FR-18. The editor provides a hierarchy of entities, an inspector that shows and edits the components of the selected entity, an asset browser, and undo and redo for editing actions. The editor also provides a play mode that restores the scene when stopped. Story #33

FR-19. When a scene is saved and then loaded, the engine restores the same entities, components, hierarchy, and asset references. Story #33

**Non-functional requirements**

NFR-1. The engine does not require graphics API features newer than the minimum OpenGL version selected by the project. This will help ensure compatibility with older and constrained graphics hardware. 

NFR-2. The ECS organizes component data to support efficient iteration over entities with matching component types. This will support the project's data-oriented design and performance objectives.

NFR-3. The engine minimizes unnecessary dynamic memory allocations during regular gameplay updates. This reduces memory-management overhead on resource-constrained hardware.

NFR-4 The engine provides runtime performance measurements, including frame time and frame rate, using a repeatable benchmark workload. This allows the team to evaluate ECS performance.

NFR-5. Given the same initial scene and the same inputs, the simulation produces the same results regardless of rendering frame rate. This makes benchmark runs comparable across hardware.

NFR-6. The engine does not depend on editor or game demo code. The build system enforces this dependency rule by building the engine as a separate library.

NFR-7. On the agreed reference configuration, the engine sustains 60 frames per second (a frame time of 16.67 ms) at the agreed benchmark entity count. The entity count will be set from the first benchmark run on the reference hardware.

NFR-8. The engine report requests for a missing component or a stale entity identifier as errors that name the entity and component, and not read or write another entity's data.

NFR-9. The engine records per-system run times from the scheduler and renderer counters (draw calls, instances, and uploaded bytes), so that frame time can be attributed to individual systems.

**Acceptance criteria (epic level) **

Entities can be created, assigned components, queried, and removed through the engine's interface.

Automated tests demonstrate that ECS systems process eligible entities correctly and do not process removed entities.

The engine runs the demo's required simulation and rendering stages in the agreed order.

The engine builds and runs on the agreed reference configuration using the selected OpenGL version.

A test shows that a stale entity identifier is rejected after its slot is reused.

A test shows that systems run in the declared phase and ordering, and that a cyclic ordering is reported as an error.

A test shows that the simulation produces identical results at two different rendering frame rates.

A scene with 100 entities sharing one mesh is drawn with one instanced draw call, as reported by the renderer counters.

A scene saved by the editor and loaded again contains the same entities, components, hierarchy, and asset references.

The isometric camera renders the scene with an orthographic projection, and the active camera can be switched at runtime.

An entity with an Animator plays a clip, and a painted tilemap is saved, loaded, drawn, and blocks movement where tiles are solid.

A benchmark run writes a log with frame time, per-system times, and renderer counters at several configured entity counts.
\
\
\
\
**Game Demo Specification**

**In scope.**

Developing a playable game demo using the custom game engine. The game will demonstrate the engine's ECS architecture, rendering capabilities, and ability to manage a large number of entities. 

The game will feature a controllable player, multiple enemy types, interactive gameplay. It will be shown from an isometric top-down view on a level built from a painted tilemap in the scene editor, with animated characters and enemies that arrive in waves. Enemies that share a mesh will be drawn with instanced rendering, so the demo exercises the engine features that matter most for performance. 

The game demo will also serve as a repeatable workload for evaluating engine performance, particularly when managing and processing large numbers of entities.

**Out of scope**

These features are not necessary to demonstrate the engine's functionality or evaluate its performance.

Online multiplayer or networking between game instances is out of scope because it would require server infrastructure. It would also bring in the variables of network latency and connection in the performance testing. It would extend the development time by requiring extra testing and debugging for testing.

Large campaigns, narrative system, and extensive level progression are out of scope since the project requires a functional gameplay experience instead of a complete game experience. Instead of spending time making extra levels and story, we can spend the time implementing gameplay mechanics necessary to demonstrate the engine.

A comprehensive inventory, crafting, or quest system. Although collecting items may be included in the gameplay loop, a comprehensive inventory and crafting system is unnecessary to show the gameplay mechanic functions.

A full game editor or user-generated content tools. Although the game demo will use the engine's basic editor and development tools when necessary, it will not be a complete content creation platform for the player.

Complex storylines, dialogue systems, or cinematic sequences. These features would drastically increase the developmental effort without significant contribution to the ECS performance evaluation that is this project's goal.

Full commercial-game features such as monetization, downloadable content, and achievement systems. This is an academic and research oriented project and not intended to be a commercially distributed game.

**Functional requirements**

FR-1. The game implements at least three distinct enemy types with distinguishable behaviors. Story #26

FR-2. When the player successfully attacks an enemy, the game updates the enemy's health or state, removing the enemy from active gameplay when its health reaches zero. Stories #26, #27

FR-3. When the player collects an available item, the game registers the collection and updates the appropriate player or game state. Story #27

FR-4. When the player provides movement input, the game updates the player's position in the corresponding direction. Story #28

FR-5. When the player selects a structure and provides a valid placement location, the game creates the selected structure within the game world. Story #29

FR-6. When the player attempts to place a structure in an invalid location, the game rejects the placement. Story #29

FR-7. The game loads its level from a scene file created in the scene editor, including a tilemap, and places the player and the starting entities from that file. Stories #29, #33

FR-8. The game displays the world from the isometric camera, and the player is able to pan, zoom, and rotate the view in quarter turns. Story #28

FR-9. When a wave is due, a spawner entity creates the wave's enemies from their archetypes, and each spawned enemy is processed by the same systems as every other enemy. Story #26

FR-10. The player and enemies play animations (for example idle, move, and attack) that match their current state. Stories #26, #28

FR-11. When the player or an enemy moves into a solid tile or into another solid entity, the game prevents the movement. Story #28

** Non-functional requirements**

NFR-1. The game runs using the custom game engine developed for the project without relying on a separate commercial game engine. This will demonstrate the functionality of the team's engine. 

NFR-2. The game remains playable on the hardware specifications established as the project's low-end hardware target. This will demonstrate the engine's suitability for resource-constrained hardware. 

NFR-3. The game provides a repeatable gameplay scenario that can be used to evaluate performance with increasing numbers of entities. This supports the project's ECS performance evaluation.

NFR-4. The game provides a benchmark mode that runs a seeded scenario with a configured number of enemies, without editor panels and with vertical sync off, and logs the engine's frame time, per-system times, and renderer counters.

**Acceptance criteria (epic level) **

A player can launch the demo using the documented instructions and enter the playable state.

The player can control the character using the documented input scheme.

The game displays the player and the required gameplay entities through the custom engine.

The core gameplay loop and the agreed win or loss condition can be demonstrated.

The demo can run the agreed benchmark at multiple configured entity counts.

Each benchmark run records entity count, simulation update time, and frame time.

The demo runs on the agreed reference configuration without reproducible crashes during the acceptance test.

The demo's tests and the required repository checks pass.

The demo's level loads from an editor-created scene file with its tilemap, and the player cannot walk through solid tiles.

The game is shown from the isometric camera and the view can be rotated in quarter turns.

Spawned enemy waves, animated characters, and instanced rendering of shared enemy meshes are visible in a recorded run.

The benchmark mode records per-system times and renderer counters in addition to entity count and frame time.

### Planned activities — the work items
	 	
Completed in Sprint 3, established the basic renderer foundation using OpenGL and SDL3. It adds vertex and fragment shaders, hard coded cube vertex data, camera, lighting, and color configuration so that a cube is rendered in an application window. This work provides the starting point for later systems, like model importing, camera controls, and lighting. The deliverables are prototype/assets/shaders/fragment_shader.glsl, prototype/assets/shaders/vertex_shader.glsl, and prototype/main.cpp, which contains the initial renderer implementation [task: #9](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/9).

During Sprint 1, I typed up the background half of the introduction section of the proposal.md. I typed it in a way where it would be readable with someone that doesn’t know this area the paper covers but has a CS degree. [task: #10](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/10). 

Completed in Sprint 1, drafted the problem and purpose portion of §1, Introduction. The writing explains the problem and limitations that motivates the project and explains the intended solution. It also keeps the discussion readable for someone with a computer science background who is unfamiliar with the project and removes the quote block guidance used during drafting. The deliverable is the problem and difference discussion in proposal/proposal.md §1 [task: #11](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/11).

During Sprint 1, I looked over the proposal.md document and filled in the cover fields required. I filled out the details about the team. I made sure to leave no brackets unfilled and ensured they are filled correctly. The deliverable is the cover section of proposal/proposal.md [task: #12](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/12). 

During Sprint 1, Developed and expanded the introductory documentation to provide an overview of the engine, its purpose, and its intended functionality. The abstract establishes the project's scope and outlines the main objectives of the engine, giving readers an understanding of what the project aims to achieve and the problems it is designed to address. [task: #16](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/16).

During Sprint 1, prepared the related work discussion in §1.1 by comparing the project's purpose and implementation with other game engines, frameworks, and ECS systems. The comparative table and prose identify established approaches considered for the project and explain how the custom engine addresses different constraints, such as focused functionality, performance measurement, and ECS experimentation. The deliverable is the related work table and supporting prose in proposal/proposal.md §1.1 [task: #34](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/34).

In Sprint 1, I wrote down the goals and objectives we are going to work on throughout the semester. I made the scope pretty small to make it achievable this semester to have a demo ready at the end of the semester. [task: #35](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/35)
During Sprint 1 I collaborated with the team to find our problem statements. Our goals were to create a game engine and a game demo. We wrote 2 problems that we aimed to solve. I was in charge of adding these to the proposal.md document. [task: #36](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/36).

Revised in Sprint 1 using feedback from Homework 4, improves the abstract and introduction in proposal/proposal.md §0–§1. The revisions clarify the project background, problem, objectives, and intended contribution while improving organization and removing placeholder brackets. The work brings the opening sections more in line with the proposal requirements and makes the scope understandable to a reader outside the project team. The deliverable is the revised §0, Abstract, and §1, Introduction, in proposal/proposal.md [task: #40](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/40).

During Sprint 1, Created a helpful system context diagram to explain the overall layout of the engine. It helps clarify the relationships and communication between different parts of the engine. This documentation also serves as a useful reference when integrating new components or making changes to the engine. [task: #47](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/47).

In Sprint 2, I implemented a CMakeLists.txt script to build the project on various platforms like Mac, Linux, and Windows. [task: #46](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/46)

Completed in Sprint 2, the task adds an architecture diagram that represents the engine and game design and identifies the relationships among the core systems. The diagram gives readers a visual overview of the ECS, rendering, editor, and demo components before they encounter the corresponding written specifications. The deliverables are the embedded architecture diagram in proposal/proposal.md, docs/design/Diagrams/architecture.png, and docs/design/architecture.md [task: #48](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/48). 


During Sprint 2, I created the game-demo.md and game-engine.md documents in the specs for the project. In both of them I went over what was in scope, out of scope, functional and non-functional requirements, and the acceptance criterias for the epics. [task: #49](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/49). 

During Sprint 2 I went back to what the team did for sprint 1 and integrated the professors advice as revisions. I fixed the formatting of proposal.md by changing the introduction from code format to text format. I also rewrote most of our objectives to be more specific and quantifiable.  [task: #50](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/50).

In Sprint 3, I added a reason for each tool we are going to use to build this project in section 4 of the proposal. [task: #58](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/58)

During Sprint 3, I added all the past issues up to that point to the proposal.md file. This included the current spring 3 and past sprints. Put them in a table listing its number, title, labels, and who the owner is.  [task: #61](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/61). 

Completed in Sprint 3, this task implements the initial ECS structure used by the prototype. The system supports entity creation, component registration and storage, entity queries, and extendable component combinations so that later engine systems do not need to wait for a more complex or fully optimized ECS implementation. The deliverables are prototype/engine/include/components/transform.hpp, prototype/engine/include/ecs_core/component_manager.hpp, prototype/engine/include/ecs_core/entity_manager.hpp, prototype/engine/include/ecs_core/component_storage.hpp, and prototype/main.cpp [task: #63](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/63). 

In Sprint 3, I add folders in our project workspace to match the architecture diagram. This provides convenience to the developers to find what they are looking for within the workspace. [task: #64](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/64).

In Sprint 3, builds an executable where a game can run with an asset folder that can be accessed during runtime. Allows the developer to ship the game when it is finished and have other users have the ability to simply download the game that works out of the box. [task: #66](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/66).

During Sprint 2, Setup the basic tooling for ImGui. In addition, integrating it with the engine and setting up the framework for other developers to work on. This integration also provides developers with the tools they need for testing, such as an FPS counter! [task: #67](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/67).

In Sprint 3, I added all the files that we will use to implement parts of the engine and the game demo. Creates a starting point for developers to start on without conflict [task: #70](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/70).

During Sprint 3, I fixed planned activities mistakes and removed prompts/guidance from section 4. Also added Environment & Resources sub-title and Diagrams sub-title to section 4. Added the system context diagram figure to Section 4 Diagrams. [task: #74](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/74). 

In Sprint 3, I created a test.cpp file where it checks the implementation of specifications (e.g the ECS system) and tests them to see if they work. Forces the developer to fix the issue that is failing tests and push a working change to the repository [task: #76](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/76).

During Sprint 4, I added a system context diagram design document link to Section 4 Specification and Design Document table. [task: #80](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/80). 

During Sprint 3, Implemented foundation for managing basic mesh components within the engine. Also allowed for the importing of mesh objects. This involved establishing the necessary component structure and integrating it into the existing engine architecture so that developers could begin creating and rendering basic 3D objects. The goal was to provide a starting point for more advanced mesh functionality and ensure the component could work alongside the engine's existing systems [task: #82](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/82).

During Sprint 4 I implemented code that uses Imgui to create a manipulate button. It has a menu for manipulating the position, rotation, and scale of a transform given an entity id. I also implemented safety features to prevent manipulation of entities without the transform component.  [task: #84](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/84).

During Sprint 4, I added paragraphs to section 1.2 of the proposal.md document. Expanded on contents in the table already in the section. [task: #86](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/86). 

During Sprint 4, I summarized docs/specs/game-engine.md and game-demo.md in prose. Talked about scope, functional requirements, non-functional requirements, acceptance criteria. [task: #87](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/87). 

During Sprint 4, I added more detailed descriptions for each tool and requirement. Went over what the tool was used for and why we needed it. Discussed why we chose those tools over others so it wasn’t just one line per tool. [task: #88](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/88). 

During Sprint 4, I added paragraphs to section 4 Figures 1 and 2 explaining them. Figure 1 was a high-level architecture diagram. Figure 2 was a system context diagram of the proposed game engine framework. [task: #89](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/89).

Implemented in Sprint 4, the task adds the draft implementation section to §4 of proposal/proposal.md. The section documents the CMake prototype, summarizes its built components and tests, and explains how the ECS, rendering, editor, camera, and supporting systems work together. It also ties the implementation description to the relevant prototype issues so that the report accurately reflects the current repository state. The deliverable is the updated §4 Implementation section in proposal/proposal.md [task: #90](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/90).

During Sprint 4, I added two short paragraphs for section 5. Added two temporary entries in the timeline for section 6. Removed template quote blocks and placeholders from both sections. [task: #91](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/91). 
 
Completed in Sprint 4, this task implements reusable camera data and input controls for the prototype. The camera component stores view related values, while the orbit camera component and system allow developers to pan, zoom, and rotate the editor viewport. These implementations establish the foundation for additional camera modes and provide usable view controls for future scene editing. The deliverables are prototype/engine/include/components/camera.hpp, prototype/engine/include/core_system/orbit_camera_system.hpp, prototype/engine/src/orbit_camera_system.cpp, and the camera integration in prototype/main.cpp [task: #92](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/92). 

Planned for Sprint 4, this task adds basic directional and ambient lighting support to the prototype. It defines light configuration structures, exposes adjustable directional and ambient properties through the editor interface, and updates the renderer so that changes are visible on objects and in the editor. The deliverables are prototype/engine/include/components/directional_light.hpp, prototype/engine/include/components/ambient_light.hpp, updates to prototype/assets/shaders/fragment_shader.glsl, and updates to prototype/main.cpp [task: #93](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/93). 

In Sprint 4, I updated the instructions in the README.md for setting up the project on windows. Allows more diversity and convenience for developers who develop exclusively on windows. [task: #94](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/94).

In Sprint 4, I moved code that was in the main.cpp file into various cpp files for cleanup. Makes developing the engine more organized and easier to check where the specifications are implemented [task: #96](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/96).

During Sprint 4, I expanded on existing paragraphs with more detail. Add more paragraphs to discuss missing introduction points. Also, added sentences to better help with the flow of the section. [task: #100](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/100).

Completed in sprint 4, this is an implementation of the loop cycle system. This allows the engine to run at a consistent speed on different machines that have different hardware. [task: #101](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/pull/118).

Completed in Sprint 4, the task updates the proposal tooling and formatting used by the Word export. It modernizes proposal/to-word.lua for the current class conversion requirements, revises the §4 table link format, and adds missing issue references so that the generated document remains synchronized with the issue board. The deliverables are the updated proposal/to-word.lua script and consistent issue-link formatting throughout proposal/proposal.md, especially in the planned activities table [task: #105](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/105). 

In Sprint 4, I added an  explanation for diagrams 1, 2, and 3 to give the reader an understanding of what they are looking at. Allows the reader to comprehend the type of specification we're trying to implement [task: #107](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/107).

Completed in Sprint 4, this task adds the project's AI usage disclosure to §7 of proposal/proposal.md. The section identifies the AI tools used during development and states the tasks for which they provided assistance, including drafting, editing, review, or technical implementation support. This documentation ensures that AI-assisted work is represented clearly and consistently instead of being omitted from the report. The deliverable is the updated §7, AI Usage, in proposal/proposal.md, with concise tool and usage details [task: #108](https://github.com/Isaiah714/CPSC490-G15-HIBBI-01/issues/108). 

## 5. Project Outcomes

The main deliverable of the project will be a game engine designed around an Entity Component System architecture. Currently, the game engine implements an early ECS system in prototype/engine/ecs_core that provides a functional foundation to build other engine systems on. The OpenGL renderer pulls model data using Assimp, pushes the data to a Mesh component in mesh.hpp, fetches the entity Transform and Mesh data and renders them using the fragment and vertex shaders in assets/shaders. Our camera system holds camera data in a Camera component, and our OrbitCameraSystem in orbit_camera_system.cpp implements a specific camera behavior to allow the user to pan, zoom, and rotate the camera in the editor. The prototype engine renders a large entity count of rotating fish models to test engine behavior and performance of the early implementation. The final engine will be optimized for use under constrained hardware resources under high entity counts. The engine will provide foundational systems for developers to create games using ECS systems, The final implementation of the engine in prototype/engine will include a more optimized entity and component management system using sparse sets architecture, an OpenGL 3.3 renderer, and a runtime loop and system scheduler, as well as more individual features, such as other camera systems for different behaviors. It will also include a basic visual scene editor for importing assets, creating game worlds, and manipulating entities and components. prototype/CMakeLists.txt will organize and build the project on Windows and Linux, pulling the required libraries that may be missing from the developer system, and installing them as necessary.

Our secondary deliverable will be a game demo, which will showcase the game engine's ability to make a game and how its features can work together. It will also provide the real world performance test for constrained hardware. The game will stress test the game engine by creating a lot of enemy entities that are active in the scene. We plan to create at least three types of enemies. We also plan to add gameplay mechanics like allowing the player to build. Since buildings will also be implemented as entities, they will further demonstrate our game engine’s capability to support large amounts of entities. We plan to implement at least three different types of buildings the player can build, each one will be upgradable to become more effective in defending against enemy attacks. We also want to create an immersive world for the player to play in. The world will be a small prebuilt environment set in a dark fantasy environment. The player will have two main tasks. One of the tasks will have the player fight against and eliminate a number of enemies. Another potential task will have the player roam the world in search of an Item, which can be found in the world or by defeating a specific enemy.

Windows Setup and Building Instructions:

For initial environment setup, install CMake and Ninja by opening Command Prompt or Powershell and run the commands `winget install Kitware.CMake` and `winget install Ninja-build.Ninja`. Then install C++26 and the compiler through the instructions at [msys2.org](https://www.msys2.org/ ), open the MSYS2 UCRT64 terminal and run `pacman -Syu` and `pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain` Then add the installed msys2 ucrt64 compiler to Windows PATH.

To build the engine, open Command Prompt or Powershell and run `cd prototype`, `cmake -B build -G Ninja`, `cd build`, and `Ninja`. Then run `./run.exe` in Powershell or `run.exe` in Command Prompt.
Linux/Mac Setup and Building Instructions:

If you’re on Mac, you would need to install CMake with HomeBrew.

Use ‘Sudo pacman -S cmake’ to install CMake on arch based systems.

To build the engine in Linux, open the terminal and run `cd prototype`, `cmake -B build -G 'Unix Makefiles'`, `cd build`, and `make` to build the project. Then run `./run` to run it.

## 6. Project Timeline

| Task (objective) | Milestone | Owner | Est. hours | Spring phase |
|---|---|---|---|---|
| Objective 1.1 | Implement engaging enemies for players to interact with  | Brian | 40 | 3rd |
| Objective 1.2 | Create a gameplay loop for a fun and interactive user experience  | Brian | 60 | 3rd |
| Objective 1.3 | Implement player inputs and level interaction  | Brandon | 40 | 2nd |
| Objective 1.4 | Design and implement immersive world building  | Brandon | 40 | 4th |
| Objective 2.1 | Implement a Basic ECS architecture for the engine  | Isaac | 50 | 1st |
| Objective 2.2 | Demonstrate multiplatform compilation  | Isaiah | 50 | 4th |
| Objective 2.3 | Create an adaptable real time render system  | Isaiah | 55 | 2nd |
| Objective 2.4 | Implement visual editor to import models, create objects, and design the game world | Homan | 55 | 1st |

ECS Implementation

The goal of the objective is to replace the prototype hash map component storage with a final sparse set implementation, and develop a more explicitly defined systems scheduling system, and more reliable entity lifetime rules. We will complete the entity allocation and recycling, component registration and storage features of the ECS core using sparse set architecture, storing a dense and sparse array for each component so that component data remains contiguous in memory for efficient CPU operations, a central entity registry, and more stable and efficient entity/component queries (Figure 4). Initially we will implement an official sparse set component management system so component storage and queries are more efficient. After which the entity management and registry can be implemented in order to more clearly store, create, and destroy entities. Finally, the systems scheduling can be implemented to allow the engine systems and additional game systems to run within the engine loop cycle in order. The final implementation milestone is an ECS architecture that supports create and destroy entity operations, add and remove component operations, and query entities by component operation, as entity reuse after deletion, and clean systems scheduling functionality.

Scene Editor Implementation

We will implement a scene editor to allow developers to create levels for their game projects. The editor will include a scene hierarchy, inspector, asset browser, scene viewport, tilemap palette, object gizmo manipulation, entity component manipulation scene save and load functionality. The current implementation allows for basic mesh importing and transform component manipulation to rotate, scale, and move objects. We will first implement the scene hierarchy to view and select objects in a readable way, then the object gizmos to allow easy entity manipulation. Once the ECS entity creation and deletion is implemented, that functionality can be implemented in the editor to add objects to the scene. The scene serializer and loader will allow developers to save their scene configuration and entity component data, reload them in the editor to add to it later on, and load them into the game system to play the level in the game. The tilemap functionality can be implemented to allow developers to build maps more easily by choosing from a palette. The final milestone is a repeatable development workflow, developers can paint a tilemap, place entities, add and manipulate components, save the scene and reopen it, and load the scene into the game to play.

Render System

The way we are going to implement the rendering system for this engine is first we need to address the current issues the render system currently has. Meshes that are the same, like the vertex attributes, textures, scale etc that are going to be rendered in big numbers need to be rendered in a batch instead of the meshes using the draw call every frame when the engine is running. Once we successfully implement the specification to render the same meshes in a batch (specification is instanced rendering), we will move on to implement our current model into an asset manager (Figure 10) and to a render system where each mesh is uploaded once to the GPU. Entities are referred through handles instead of having their own buffers. Then we will implement texture loading by utilizing the stb_image library to parse the texture images for us. After that, we will implement the rendering pipeline. The rendering pipeline will gather entities that are currently alive in the scene each frame. It will cull those entities that are outside the camera's view, sort the entities by shader, the texture and mesh, and we would write the camera data once per frame into a shared buffer. Then we will add instanced rendering. If entities share the same attributes like having the same mesh, texture, or material those entities are drawn with a single draw call. To make our rendering system adaptable, we will use different camera types. We will use an orbit camera where the user can freely roam the game world and an isometric orthographic camera that will be used for the game scene. Then the entities can select the shaders and materials through handles which prevents the entities obtaining a copy of each shader, they can just point to the current shader they are going to use. Then we plan to implement a tilemap where the user can use a paint brush tool to draw the tiles onto the screen. 

Player Inputs and Level Interaction

We plan to have events in the engine where users would be able to program and create custom events on specific input. This would make implementing a game demo relatively simple as we swap and change the events with ease. For example, the controls that would mainly be for people with a Mouse and Keyboard. Where as a user of the engine, you would be able to hook up specific events with specific actions like an event. For the actual demo itself, we would hope to just have Mouse and Keyboard controls. We imagine controls for all the requirements of the game, such as the movement and the attacks. Although it would be great to support consoles. We believe that it’s easier to scope our game within this tight requirement. For the level interaction, we hope to make a game that’s as interactive as possible for the player. In which, every enemy is able to respond in real time with the player’s input in a timely and performant fashion.

Game Enemies

We plan to make a hack ‘n’ slash roguelike survival game where the player is surrounded by large quantities of enemies. Enemies will be a major part of our game and will demonstrate how well our ECS Game Engine will handle having tons of active enemies at once. Our goal is to add at least 3 enemies, each with unique mechanics related to them. Our main enemy will likely be a skeleton, which will use melee attacks to attack the player. We may also add other enemies like ranged enemies or enemies that use explosives as an attack. The enemies should each have main attacks and heavy attacks. Main attacks will consist of a simple sword swing, or a bow shot. Heavy attacks can consist of strong sword attacks or a stronger and faster projectile shot, which deal more damage than main attacks, but have a higher cooldown.

Demo Gameplay Loop

The game will have a simple gameplay loop. The player must try to survive as long as possible without dying. The player starts weak, but so do enemies. As the player eliminates enemies, the player can become more powerful. As time goes on, enemies also become stronger and stronger. The player may also be given sub-tasks like eliminating an amount of enemies, or exploring the world to gather items. We will need to balance the game to give players a challenge as they grow stronger, but also give players occasional breaks. For the player to become more powerful, the player can level up, which will provide them options to increase stats that will help them survive. For example, a player may be given options to increase health, attack damage, and defense. We plan to have a variety of options for the player, given at least 12 options with 3 being randomly selected. Options can increase a base stat, or heavily increase a stat at the cost of decreasing another, like having higher attack damage but decreases health slightly.

World Building

The game demo will have three unique building templates. We will use those building templates and the tilemaps used in the engine to create the level that the player will play on. The level will be designed both to balance the gameplay loop and to showcase the number of entities and how the ECS system helps with that number of entities. We will also implement all the animations for the player and enemies. These animations would include attacking, moving, and dying. Audio will also be added to the game for the player character, enemies, and world itself. The milestone will be reached when all building placeholders are replaced and all planned animations and audio  are implemented.

Final Multiplatform Compilation

Our final objective will be to support Multiplatform Compilation. We are targeting the Windows, MacOS, and Linux Operating systems. Source code should be edited with the C++ Preprocessor to detect the Operating system and compile Operator System specific code to allow for all the platforms to compile the source code and run their own required code. This will allow our game engine and games created with it to compile and load on all 3 major Operating Systems.

Testing

We want the software to be as reliable as possible. To achieve this goal, we plan to add unit tests throughout our software, test the game engine, and manually play through the game demo. We also plan on the game and engine to be as performant as possible, discussed in the next section.

Benchmarking

Based on Section 3.4, we’re planning on aiming Intel Core i3/i5 (Sandy Bridge or newer) as our least performant hardware to play the demo at. We imagine that the game would be able to run at least 60 fps at normal gameplay for every level of hardware specification. However, we imagine the lower end hardware would start to suffer when gameplay gets too intense. But we still want most players to still have a fun optimized experience. So we want to at least be able to consistently simulate 10,000 entities within a single scene for those with less performant hardware.

## 7. AI Usage

ChatGPT: Assisted with outlining and brainstorming for Sections 0 and 1 of the proposal, game engine and demo design specification documents, and loop cycle diagram prose. The initial drafts of the proposal's prose and documents were written by team members and subsequently revised by group members. Assisted in initial code for model loading which was reviewed and subsequently added into the engine. ChatGPT took account of 30% of the actual code for model loading that was put into the game, as we decided that it wasn’t quite what we were looking for within the code.

Gemini: Assisted with debugging the linking of the SDL3 and Assimp libraries and with configuring the CI YAML file to detect CMake which accounted for about 30%. The team thoroughly reviewed all generated output to understand the code and ensure it met the requirements. The output was then tested to verify that it functioned correctly. It was used to generate installation scripts for platforms for Windows and Linux to install all the tools needed to build the project. The installation script Gemini generated was to automatically install SDL3, Assimp, and ImGui.

Claude: Used to generate 50% of code for the loop cycle system to give the engine a consistent runtime speed. It generated some TODO's for the other developer to use when implementing the physics implementation which accounted for 20%. Also, it was used to generate and revise diagrams such as the architecture, system context, module dependencies, ECS core classes, Spare set layout and Entity lifecycle, System scheduler, Game loop, Input pipeline, Component catalog, Asset Manager and handles, Render pipelines, Instanced rendering, Animation, Camera, Tilemap, Scene editor, and Benchmarking and Profiling which accounted for 80% of diagrams. It was also used as a guide on how to implement the project.

### Section credits
Section 0: Brandon Cole

Section 1: Brian Ayala, Brandon Cole, Isaac Morrell

Section 1.1: Isaac Morrell

Section 1.2: Brandon Cole, Brian Ayala

Section 2: Brandon Cole

Section 3: Homan Qiu

Section 4: Isaiah Padilla, Brandon Cole, Isaac Morrell

Section 5: Isaac Morrell, Brian Ayala

Section 6: Homan Qiu, Isaiah Padilla, Brian Ayala, Brandon Cole, Isaac Morrell

Section 7: Homan Qiu, Isaiah Padilla

## 8. References

[1] Get started with Unity. https://docs.unity.com/en-us/engine/6000.7/manual/get-started/with-unity. Dec 13, 2026\
[2] Entity component system introduction. https://docs.unity.cn/Packages/com.unity.entities%401.4/manual/concepts-ecs.html. Dec 15, 2026\
[3] Understanding the Basics. https://dev.epicgames.com/documentation/unreal-engine/understanding-the-basics-of-unreal-engine. Dec 14, 2026\
[4] MassEntity Overview. https://dev.epicgames.com/documentation/unreal-engine/overview-of-mass-entity-in-unreal-engine?lang=en-US. Dec 15, 2026\
[5] Introduction to Godot. https://docs.godotengine.org/en/stable/getting_started/introduction/introduction_to_godot.html. Dec 14, 2026\
[6] Godot's design philosophy. https://docs.godotengine.org/en/latest/getting_started/introduction/godot_design_philosophy.html. Dec 14, 2026\
[7] Chapter 01: What is MonoGame? https://docs.monogame.net/articles/tutorials/building_2d_games/01_what_is_monogame/. Dec 15, 2026\
[8] ECS. https://bevy.org/learn/quick-start/getting-started/ecs. Dec 15, 2026\
[9] Flecs. https://www.flecs.dev/flecs/. Oct 11, 2026\
[10] EnTT. https://github.com/skypjack/entt. Oct 11, 2026\
[11] Cox, L., Williams, B., Vickers, J., Ward, D., and Headleand, C. "Run-time Performance Comparison of Sparse-set and Archetype Entity-Component Systems." EG UK Computer Graphics and Visual Computing, 2025. https://diglib.eg.org/items/6e291ae6-e32c-4c21-a89b-021fd9986ede.
