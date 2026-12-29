# Generate a one-build test signing key. Never reuse it as a production key.
# Only the public key initializer enters the kernel binary.
foreach(required CNOR_ENVELOPE_TOOL CNOR_OPENSSL CNOR_UNSIGNED CNOR_SIGNED CNOR_PUBLIC_HEADER)
    if(NOT DEFINED ${required})
        message(FATAL_ERROR "Missing signed smoke argument: ${required}")
    endif()
endforeach()
set(message_file "${CNOR_SIGNED}.message")
set(signature_file "${CNOR_SIGNED}.signature")
set(private_file "${CNOR_SIGNED}.ephemeral.pem")
set(public_der "${CNOR_SIGNED}.public.der")
file(REMOVE "${CNOR_SIGNED}" "${CNOR_PUBLIC_HEADER}" "${private_file}")
execute_process(COMMAND "${CNOR_ENVELOPE_TOOL}" prepare "${CNOR_UNSIGNED}" "${message_file}"
    RESULT_VARIABLE result)
if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Could not prepare signed module message")
endif()
execute_process(COMMAND "${CNOR_OPENSSL}" genpkey -algorithm ED25519 -out "${private_file}"
    RESULT_VARIABLE result)
if(NOT result STREQUAL "0")
    file(REMOVE "${private_file}")
    message(FATAL_ERROR "Could not create ephemeral Ed25519 smoke key")
endif()
execute_process(COMMAND "${CNOR_OPENSSL}" pkey -in "${private_file}" -pubout -outform DER -out "${public_der}"
    RESULT_VARIABLE pub_result)
execute_process(COMMAND "${CNOR_OPENSSL}" pkeyutl -sign -rawin -inkey "${private_file}"
    -in "${message_file}" -out "${signature_file}" RESULT_VARIABLE sig_result)
file(REMOVE "${private_file}")
if(NOT pub_result STREQUAL "0" OR NOT sig_result STREQUAL "0")
    message(FATAL_ERROR "Could not sign the independent native module")
endif()
execute_process(COMMAND "${CNOR_ENVELOPE_TOOL}" finish "${message_file}" "${signature_file}" "${CNOR_SIGNED}"
    RESULT_VARIABLE result)
execute_process(COMMAND "${CNOR_ENVELOPE_TOOL}" public "${public_der}" "${CNOR_PUBLIC_HEADER}"
    RESULT_VARIABLE pub_result)
if(NOT result STREQUAL "0" OR NOT pub_result STREQUAL "0")
    file(REMOVE "${CNOR_SIGNED}" "${CNOR_PUBLIC_HEADER}")
    message(FATAL_ERROR "Could not assemble the signed module fixture")
endif()
