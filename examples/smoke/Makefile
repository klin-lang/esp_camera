KLIN ?= klin

.PHONY: emit clean gcc

emit: out/smoke.c

out/smoke.c: smoke.kl $(wildcard ../../esp_camera/*.kl)
	@mkdir -p out
	@case "$(KLIN)" in \
	  *.dart) dart run "$(KLIN)" --emit-c smoke.kl ;; \
	  *) "$(KLIN)" --emit-c smoke.kl ;; \
	esac

# Link against host stubs (no IDF).
gcc: emit
	gcc -O0 -Wall -Wextra -I stubs -I ../../esp_camera \
	  out/smoke.c stubs/cam_idf.c -o out/smoke
	./out/smoke

clean:
	rm -rf out
