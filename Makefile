# Copyright 2026 rock3tsprocket
#
# Redistribution and use in source and binary forms, with or without modification, are permitted
# provided that the following conditions are met:
#
# 1. Redistributions of source code must retain the above copyright notice, this list of conditions and
# the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions
# and the following disclaimer in the documentation and/or other materials provided with the
# distribution.
#
# 3. Neither the name of the copyright holder nor the names of its contributors may be used to
# endorse or promote products derived from this software without specific prior written permission.
# 
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS”
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
# FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
# DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
# SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
# CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
# TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
# THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

# This is the makefile for libcrazy but modified a bit for a Brainf**k interpreter.

# Environment variables
CROSS_COMPILE := 
CC := ${CROSS_COMPILE}cc
CFLAGS := -g -O2
LDFLAGS := 
PREFIX := /usr/local

.PHONY: all
all: bf bf-optimizing
	@printf " The interpreter should be built now (\`bf\` and/or \`bf-optimizing\`).\n \
	If you want to install it, run 'make install[-bf|-optimizing]'.\n \
	If you don't want it to install to /usr/local, do\n \
	'make PREFIX=[install location] install[-bf|-optimizing]'.\n"
	
bf:
	${CC} ${CFLAGS} -o bf bf.c ${LDFLAGS}
bf-optimizing:
	${CC} ${CFLAGS} -DOPTIMIZED_VERSION -o bf-optimizing bf.c
	
.PHONY: clean clean-bf clean-optimizing
clean: clean-bf clean-optimizing

clean-bf:
	rm -f bf
clean-optimizing:
	rm -f bf-optimizing

.PHONY: install install-bf install-optimizing
install: install-bf install-optimizing

install-bf:
	install --mode=755 bf ${DESTDIR}${PREFIX}/bin
install-optimizing:
	install --mode=755 bf-optimizing ${DESTDIR}${PREFIX}/bin
