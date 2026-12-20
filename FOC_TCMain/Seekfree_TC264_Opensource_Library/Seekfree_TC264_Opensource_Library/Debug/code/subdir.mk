################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
"../code/menu.c" \
"../code/menu_func.c" \
"../code/rotary_encoder.c" \
"../code/uart_data.c" \
"../code/uart_withmain.c" 

COMPILED_SRCS += \
"code/menu.src" \
"code/menu_func.src" \
"code/rotary_encoder.src" \
"code/uart_data.src" \
"code/uart_withmain.src" 

C_DEPS += \
"./code/menu.d" \
"./code/menu_func.d" \
"./code/rotary_encoder.d" \
"./code/uart_data.d" \
"./code/uart_withmain.d" 

OBJS += \
"code/menu.o" \
"code/menu_func.o" \
"code/rotary_encoder.o" \
"code/uart_data.o" \
"code/uart_withmain.o" 


# Each subdirectory must supply rules for building sources it contributes
"code/menu.src":"../code/menu.c" "code/subdir.mk"
	cctc -cs --dep-file="$*.d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/FOC/FOC_TCMain/Seekfree_TC264_Opensource_Library/Seekfree_TC264_Opensource_Library/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
"code/menu.o":"code/menu.src" "code/subdir.mk"
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
"code/menu_func.src":"../code/menu_func.c" "code/subdir.mk"
	cctc -cs --dep-file="$*.d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/FOC/FOC_TCMain/Seekfree_TC264_Opensource_Library/Seekfree_TC264_Opensource_Library/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
"code/menu_func.o":"code/menu_func.src" "code/subdir.mk"
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
"code/rotary_encoder.src":"../code/rotary_encoder.c" "code/subdir.mk"
	cctc -cs --dep-file="$*.d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/FOC/FOC_TCMain/Seekfree_TC264_Opensource_Library/Seekfree_TC264_Opensource_Library/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
"code/rotary_encoder.o":"code/rotary_encoder.src" "code/subdir.mk"
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
"code/uart_data.src":"../code/uart_data.c" "code/subdir.mk"
	cctc -cs --dep-file="$*.d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/FOC/FOC_TCMain/Seekfree_TC264_Opensource_Library/Seekfree_TC264_Opensource_Library/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
"code/uart_data.o":"code/uart_data.src" "code/subdir.mk"
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
"code/uart_withmain.src":"../code/uart_withmain.c" "code/subdir.mk"
	cctc -cs --dep-file="$*.d" --misrac-version=2004 -D__CPU__=tc26xb "-fD:/FOC/FOC_TCMain/Seekfree_TC264_Opensource_Library/Seekfree_TC264_Opensource_Library/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
"code/uart_withmain.o":"code/uart_withmain.src" "code/subdir.mk"
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code

clean-code:
	-$(RM) ./code/menu.d ./code/menu.o ./code/menu.src ./code/menu_func.d ./code/menu_func.o ./code/menu_func.src ./code/rotary_encoder.d ./code/rotary_encoder.o ./code/rotary_encoder.src ./code/uart_data.d ./code/uart_data.o ./code/uart_data.src ./code/uart_withmain.d ./code/uart_withmain.o ./code/uart_withmain.src

.PHONY: clean-code

