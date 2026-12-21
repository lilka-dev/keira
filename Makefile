ENV ?= v2

CPPCHECK ?= cppcheck
CLANG_FORMAT ?= $(shell command -v clang-format-20 2>/dev/null || echo clang-format)

help: ## Show this help
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | awk 'BEGIN {FS = ":.*?## "}; {printf "\033[36m%-16s\033[0m %s\n", $$1, $$2}'

all:
	pio -f -c vim run -e $(ENV)

upload-usb:
	pio -f -c vim run --target upload -e $(ENV)

clean:
	pio -f -c vim run --target clean -e $(ENV)

program:
	pio -f -c vim run --target program -e $(ENV)

update:
	pio -f -c vim update

compile_commands:
	pio run -t compiledb -e $(ENV)

uploadfs:
	pio run -t uploadfs -e $(ENV)

.PHONY: clang-format
clang-format: ## Run clang-format check
	find \
		. \
		-not \( -name .ccls-cache -prune \) \
		-not \( -name .pio -prune \) \
		-not \( -name doomgeneric -prune \) \
		-not \( -name bak -prune \) \
		-not \( -name SimpleFTPServer -prune \) \
		-not \( -name LodePNG -prune \) \
		-iname *.h \
		-o -iname *.cpp \
		-o -iname *.c \
		-o -iname *.hpp \
		-o -iname *.h \
		| xargs $(CLANG_FORMAT) --dry-run --Werror

.PHONY: cppcheck
cppcheck: ## Run cppcheck check
	$(CPPCHECK) . -i.ccls-cache -i.pio -idoomgeneric -ibak -iSimpleFTPServer -iLodePNG \
		--enable=performance,style \
		--suppress=knownPointerToBool \
		--suppress=noCopyConstructor \
		--suppress=noOperatorEq \
		--suppress=useStlAlgorithm \
		--inline-suppr \
		--error-exitcode=1
.PHONY: checklang
checklang: ## Run localization files check
	python tools/checklang.py

.PHONY: layer_audit
layer_audit: ## Run audit on source code
	python tools/layer_audit.py

REFACTOR_DIR ?= refactor
REFACTOR_SRC ?= src
REFACTOR_PASSES ?= 10
AST_GREP ?= ast-grep

# Fingerprint of every source file, to see when the rules have nothing left to change
refactor_sum = find $(REFACTOR_SRC) -type f -exec cksum {} + | sort -k3

# Applies every rule from $(REFACTOR_DIR)/*.yml (sgconfig.yml points ast-grep there) to $(REFACTOR_SRC),
# in the directory $(1):
#  - ast-grep keeps only one of two overlapping fixes per run, e.g. for file.read(buf, file.size()) the
#    read and the size, the other one is left for the next run. So it runs until nothing changes.
#  - only the files that changed are clang-formatted, so the result passes `make clang-format`
#  - then every rule is run once more as an error: anything that is still reported (a call the rules
#    can't convert, or the passes ran out) fails the build
define refactor_apply_in
cd $(1) && \
before=$$(mktemp) && after=$$(mktemp) && \
$(refactor_sum) > $$before && \
for pass in $$(seq 1 $(REFACTOR_PASSES)); do \
	sum=$$($(refactor_sum) | cksum); \
	$(AST_GREP) scan --update-all $(REFACTOR_SRC) > /dev/null 2>&1; \
	[ "$$sum" != "$$($(refactor_sum) | cksum)" ] || break; \
done && \
$(refactor_sum) > $$after && \
changed=$$(diff $$before $$after | sed -n 's/^> [0-9]* [0-9]* //p') && \
{ [ -z "$$changed" ] || echo "$$changed" | xargs $(CLANG_FORMAT) -i; } && \
rm -f $$before $$after && \
$(AST_GREP) scan --error $(REFACTOR_SRC)
endef

.PHONY: refactor
refactor: ## Dry run of refactor/*.yml (ast-grep): show what refactor_apply would change, exit 1 if there is something
	@tmp=$$(mktemp -d) && trap 'rm -rf $$tmp' EXIT && \
	cp -R sgconfig.yml .clang-format $(REFACTOR_DIR) $(REFACTOR_SRC) $$tmp/ && \
	status=0; \
	( $(call refactor_apply_in,$$tmp) ) || status=1; \
	diff -ruN $(REFACTOR_SRC) $$tmp/$(REFACTOR_SRC) | sed "s|$$tmp/||" > $$tmp/refactor.diff; \
	cat $$tmp/refactor.diff; \
	if [ -s $$tmp/refactor.diff ]; then \
		echo "refactor: $$(grep -c '^diff ' $$tmp/refactor.diff) file(s) would change, run 'make refactor_apply'"; \
		status=1; \
	else \
		echo "refactor: nothing to change"; \
	fi; \
	exit $$status

.PHONY: refactor_apply
refactor_apply: ## Apply refactor/*.yml (ast-grep) to the sources, exit 1 if something could not be converted
	@$(call refactor_apply_in,.)
