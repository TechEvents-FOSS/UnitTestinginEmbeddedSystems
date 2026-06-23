CEEDLING = ceedling

.PHONY: test coverage clean generate_mocks

test:
	$(CEEDLING) test:all

coverage:
	$(CEEDLING) gcov:all

clean:
	rm -rf build

generate_mocks:
	$(CEEDLING) test:all