target_sources(${PROJECT_NAME}
    PRIVATE
        constants.cxx
        ball.cxx
        button.cxx
        simulation.cxx
        main.cxx
    PUBLIC
        FILE_SET HEADERS
        FILES 
            constants.h
            ball.h
            button.h
            simulation.h
)