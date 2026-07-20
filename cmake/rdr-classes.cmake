include(FetchContent)
message(STATUS "RDR-Classes")
FetchContent_Declare(
    RDR-Classes
    GIT_REPOSITORY https://github.com/YimMenu/RDR-Classes.git
    GIT_TAG        30ffb972079e1f61b7035d2dfc23d2ce642e7513
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(RDR-Classes)
set_property(TARGET RDR-Classes PROPERTY CXX_STANDARD 23)

# Patch CTrainConfig.hpp: replace undefined 'uint' with 'uint32_t'
FetchContent_GetProperties(RDR-Classes SOURCE_DIR _rdr_src)
set(_ctrain "${_rdr_src}/train/CTrainConfig.hpp")
if(EXISTS "${_ctrain}")
    file(READ "${_ctrain}" _ctrain_content)
    string(REPLACE "\tuint _0x535A0BBE;" "\tuint32_t _0x535A0BBE;" _ctrain_content "${_ctrain_content}")
    string(REPLACE "\tuint m_ModelId;"   "\tuint32_t m_ModelId;"   _ctrain_content "${_ctrain_content}")
    file(WRITE "${_ctrain}" "${_ctrain_content}")
endif()
