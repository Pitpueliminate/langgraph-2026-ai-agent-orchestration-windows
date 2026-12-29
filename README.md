<p align="center"><img src="screenshots/logo.png" alt="LangGraph 2026 logo" width="96"></p>
<h1 align="center">LangGraph 2026</h1>
<p align="center">Low-level orchestration framework for stateful agents: graphs, checkpoints, interrupts and LangGraph Studio in one MIT-licensed Python package</p>
<p align="center"><b>LangGraph 2026 1.3.6 — free download for Windows 10/11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.3.6-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_langgraph-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

LangGraph is the low-level orchestration framework from LangChain, Inc. for long-running, stateful agents. Nodes and edges form a graph over a typed state; a checkpointer saves the state after every super-step, so a run resumes at the last good step after a crash; and interrupt() pauses a graph so a person can approve, edit or reject before the next node fires. The repository github.com/langchain-ai/langgraph had 46,927 stars and 8,201 forks on 28 December 2026, its last push was the same day, and the code is MIT licensed. The latest release is 1.3.6, published on 22 December 2026, and the same 1.3.6 package is on PyPI with Python 3.11 and up.

The monorepo carries the core langgraph package plus langgraph-checkpoint, langgraph-checkpoint-sqlite, langgraph-checkpoint-postgres, langgraph-prebuilt, langgraph-sdk and the langgraph-cli; the JavaScript twin lives in langchain-ai/langgraphjs. Core dependencies of 1.3.6 are langchain-core 1.4.7 or newer, langgraph-checkpoint 4.4.2 or newer, langgraph-sdk 0.4.16 or newer, langgraph-prebuilt 1.2.x, xxhash and pydantic 2.7.4 or newer. LangGraph is built by the LangChain team but the README notes it can be used without LangChain.

Two tools sit around the library. langgraph dev starts a local Agent Server on 127.0.0.1:2024 with hot reload and opens LangGraph Studio, the visual debugger that draws the graph, shows the thread state as formatted JSON and lets you resume an interrupt from a panel. langgraph build turns the same project into a Docker image, and langgraph deploy pushes an Agent Server image to LangSmith with a LANGSMITH_API_KEY. Everything about the framework itself is free and runs locally; LangSmith, the hosted tracing and deployment platform, is the paid piece.

## Screenshots

![LangGraph Studio showing a running agent graph with the callModel node and end node, an input panel with the example string, and the Interrupts tab beside an Online status line for localhost](screenshots/langgraph-2026-2.jpg)

![LangGraph Studio on a new thread: LangGraph UI header, Messages input with the Configurable panel and Submit button, and Deploy, Configure and Open in VSCode links in the footer](screenshots/langgraph-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_langgraph-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Typed graph state:** StateGraph takes a schema, a TypedDict, a Pydantic model or a dataclass, and every node receives the current state and returns a partial update. Reducers attached with Annotated decide how updates merge, so an append-only message list and an overwritten counter can live in the same state object. Start and end are marked with START and END constants, and compiled graphs are immutable, so one compiled object can serve many threads.
- **Control flow:** add_edge wires a fixed transition, add_conditional_edges picks the next node at runtime from a function or a routing map, and Send fans work out to parallel branches with their own input. Command combines a state update and a jump in one return value, subgraphs nest a compiled graph as a node, and recursion_limit caps how many super-steps a run may take.
- **Durable execution:** Pass a checkpointer when compiling and LangGraph writes the state after every super-step. After a failure, invoke the graph again with the same thread_id and it continues from the last completed step instead of the beginning. get_state and get_state_history read the latest snapshot or the full timeline of checkpoints for a thread, which is also how you replay or branch a run.
- **Human-in-the-loop:** Call interrupt() inside a node and the graph stops, saves the checkpoint and returns the payload. A reviewer inspects or edits the state with update_state, then resumes by invoking with Command(resume=value); the node restarts and the interrupt call returns that value. That single mechanism covers approval gates, edit-before-send and review of a tool call before it runs.
- **Short and long-term memory:** Short-term memory is the checkpointed state of one thread. For facts that outlive a thread, a BaseStore with namespaces keeps them across sessions; InMemoryStore ships with the library and the Postgres store keeps them in a database. Nodes can read or write the store on demand, or in a background step after replying, which is the pattern the docs call hot path versus background.
- **Streaming:** graph.stream takes stream_mode values, updates, messages, custom or debug, and astream_events exposes the raw event stream. updates emits each node's state patch as it happens, messages emits LLM tokens with metadata for token-by-token output, and custom lets a node push its own progress payloads into the same stream.
- **Prebuilt agents and multi-agent:** langgraph-prebuilt bundles create_react_agent, ToolNode, validation helpers and Agent Inbox schemas; installing langgraph pulls it in. The JavaScript repository also carries langgraph-supervisor and langgraph-swarm packages, and the docs cover supervisor, swarm and hierarchical teams built as subgraphs.
- **CLI and local Agent Server:** langgraph new PATH --template scaffolds a project with a langgraph.json config. langgraph dev runs the Agent Server on 127.0.0.1:2024 with hot reload and opens Studio in a browser, with --no-reload, --no-browser and --debug-port flags. langgraph build tags a Docker image, langgraph dockerfile writes the Dockerfile out, and langgraph deploy pushes to LangSmith. Note that langgraph up is deprecated and, from 1 February 2027, billed as a self-hosted standalone Agent Server.
- **LangGraph Studio and LangSmith:** Studio draws the graph while the run is live, shows the current state as Pretty JSON, lists threads, and exposes Interrupts so you can resume a paused graph without touching the terminal. LangSmith adds tracing, evaluation and deployment for the same graphs; the framework itself does not require a LangSmith account.
- **Ecosystem:** LangGraph is the base layer under LangChain agents, Deep Agents, and the MCP adapters, and the JavaScript and Python SDKs share the API. Docs, reference pages and a free LangChain Academy course cover streaming, memory, persistence and the design patterns, and the repository carries an MIT license and an open contributing guide.

## What's new in 1.3.6

- **Typed graph state**
- **Control flow**
- **Durable execution**
- **Human-in-the-loop**

## How to install

1. Install Python 3.12 from python.org and make a virtual environment: py -3.12 -m venv C:\langgraph\.venv, then activate it with C:\langgraph\.venv\Scripts\activate. Install the library with pip install -U langgraph, or uv add langgraph if you use uv.
2. Define a state with MessagesAnnotation or your own TypedDict, add nodes with add_node, connect them with add_edge or add_conditional_edges, and compile the graph with graph.compile(). A minimal chatbot is a StateGraph over MessagesAnnotation with one callModel node that invokes your chat model on state["messages"].
3. Add persistence: pip install langgraph-checkpoint-sqlite for a local file, pass checkpointer=SqliteSaver(conn) to compile, then invoke with config={"configurable": {"thread_id": "chat-1"}}. Calling invoke again with the same thread_id continues the conversation.
4. Pause for a human: raise interrupt({"question": ...}) inside a node, read the pending value from graph.get_state(config).tasks, change the state with update_state if needed, then resume with graph.invoke(Command(resume=value), config).
5. Build a project for Studio: pip install -U "langgraph-cli[inmem]", run langgraph new . --template new-langgraph-project-python, put your graph in the langgraph.json entrypoint and run langgraph dev. The browser opens Studio on http://127.0.0.1:2024 with the graph drawn and an input panel.
6. Package or ship it: langgraph build -t my-agent locally with Docker Desktop, langgraph dockerfile Dockerfile to keep the generated Dockerfile, or set LANGSMITH_API_KEY and run langgraph deploy to push the Agent Server image to LangSmith.
7. Reach for the higher layers only after the graph works: LangChain agents and Deep Agents wrap LangGraph, MCP adapters bridge tool servers, and the JavaScript packages in langchain-ai/langgraphjs expose the same graph API on Node.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit; macOS and Linux take the same commands | Windows 11 with WSL2 if you plan to run the Docker CLI commands |
| Python | Python 3.11, 3.12 or 3.13; langgraph 1.3.6 declares requires-python >=3.11 | A dedicated 3.12 virtual environment per project |
| Package install | pip install -U langgraph, or uv add langgraph; langgraph-cli needs the inmem extra for local dev mode | uv add langgraph and uv add "langgraph-cli[inmem]" |
| Model provider | langchain-core chat models for OpenAI, Anthropic, Google, Groq, Ollama and others, configured in your own code | A key in an environment variable such as OPENAI_API_KEY or ANTHROPIC_API_KEY |
| Persistence | InMemorySaver for tests, langgraph-checkpoint-sqlite for a local file, langgraph-checkpoint-postgres for a shared database | Postgres checkpoint store for anything long-running |
| Docker (optional) | Docker Desktop is only needed for langgraph build, langgraph dockerfile and the deprecated langgraph up | Docker Desktop with the WSL2 backend, 8 GB RAM or more |

## Compatibility

- Windows 10 and Windows 11 x64; macOS and Linux use the same pip commands
- Python 3.11 to 3.13; langgraph 1.3.6 requires Python 3.11 or newer
- Core 1.3.6 dependencies: langchain-core >=1.4.7,<2, langgraph-checkpoint >=4.4.2,<5, langgraph-sdk >=0.4.16,<0.5, langgraph-prebuilt >=1.2.0,<1.3, xxhash >=3.5, pydantic >=2.7.4
- Checkpointers: InMemorySaver, langgraph-checkpoint-sqlite, langgraph-checkpoint-postgres
- CLI: langgraph new, dev, build, dockerfile, deploy, up (deprecated) via langgraph-cli; dev mode needs the [inmem] extra
- Studio: local LangGraph Studio served by langgraph dev on port 2024; LangSmith Studio and tracing are the hosted edition
- JavaScript packages ship from langchain-ai/langgraphjs with the same graph API
- License: MIT for the framework; LangSmith is a separately billed hosted service

## FAQ

<details>
<summary>Is LangGraph free?</summary>

The framework is free and open source under MIT: the core package, checkpointers, prebuilt agents, SDK and the CLI all run on your machine. You pay your model provider for tokens. LangSmith, the hosted tracing, evaluation and deployment platform, is a separate paid service, and the docs mark a few LangGraph Platform features as commercial.

</details>

<details>
<summary>Do I need LangChain to use LangGraph?</summary>

No. The README says LangGraph is built by LangChain, Inc. but can be used without LangChain. In practice most examples use langchain-core chat models as nodes, since langchain-core is already a dependency, and LangChain agents sit on top of LangGraph rather than under it.

</details>

<details>
<summary>What is the difference between LangGraph and LangChain agents?</summary>

LangGraph is the low-level layer: you declare state, nodes and edges, and you choose when to checkpoint, loop or pause. LangChain agents and the newer Deep Agents package build on it with higher-level loops, tool calling and planning. Start with the high-level agent if it fits; drop to a StateGraph when you need a custom loop, a branch, a review step or stricter state control.

</details>

<details>
<summary>How does resuming a crashed run work?</summary>

Compile the graph with a checkpointer, for example SqliteSaver or PostgresSaver, and always pass the same thread_id in config. Each super-step writes a checkpoint, so a new process that invokes the graph with that thread_id picks up from the last completed step. get_state returns the latest checkpoint, get_state_history lists the timeline, and invoking from an earlier checkpoint forks the run.

</details>

<details>
<summary>Why did langgraph dev complain about langgraph-api or inmem?</summary>

Dev mode runs the Agent Server locally, which lives in langgraph-api and is pulled in by the inmem extra. Install it with pip install -U "langgraph-cli[inmem]" or uv add "langgraph-cli[inmem]". Plain langgraph-cli only carries the CLI and the SDK client, so langgraph build and deploy work but langgraph dev cannot start the server.

</details>

<details>
<summary>Is langgraph up still supported?</summary>

The CLI README marks langgraph up as deprecated: use langgraph dev with langgraph-api 0.19.0 or newer for local work, and langgraph build plus a LangSmith or self-hosted Agent Server for production. It also states that from 1 February 2027 usage of langgraph up is billed as a self-hosted standalone Agent Server.

</details>

<details>
<summary>Does LangGraph work offline or with a local model?</summary>

Yes, as long as the model is reachable. Nothing in the graph machinery calls the network; only the chat model nodes do. Point langchain-core at a local server such as Ollama or vLLM, or at any OpenAI-compatible endpoint, and keep checkpoints in SQLite or Postgres. Studio and the CLI still work locally without a LangSmith account.

</details>

<details>
<summary>Where did the screenshots come from?</summary>

Both are LangGraph Studio captures taken from the official repositories. The first, from libs/cli/js-examples/static/studio.png in langchain-ai/langgraph, shows a running agent graph with the callModel and end nodes, an input panel and the Interrupts tab next to an Online status line. The second, from the LangGraph.js docs concepts folder, shows Studio on a fresh thread with the Messages input, Configurable panel and Submit button.

</details>

<details>
<summary>What can LangGraph not do?</summary>

It is not an agent by itself: there is no built-in planner, tool registry, prompt library or UI beyond Studio, and you still write the nodes. Streamed state is only as durable as the checkpointer you configure, in-memory checkpoints vanish with the process, and a graph that loops without a recursion_limit or a human gate will burn tokens until the limit trips.

</details>

<details>
<summary>Where can I download LangGraph 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the LangGraph 2026 1.3.6 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: langgraph 2026 free download, langgraph 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_langgraph-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

*Search tags: langgraph 2026 · langgraph 2026 free download · langgraph 2026 full version · langgraph 2026 offline installer · langgraph 2026 windows 11 · langgraph 2026 windows 10 · langgraph 2026 setup · langgraph 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2024 LangChain, Inc.
